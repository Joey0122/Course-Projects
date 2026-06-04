/*
 * Critical Thinking:
 * Give one concrete example in your code where dispatch through a function pointer replaces what would otherwise be a long if-else chain over plugin names.
 * Answer: In `simulateCreature`, conditional jumps utilizing `plugin_entry_t::sensor` are executed as `if (plugin->sensor(creature, grid))`.
 * Why is the function pointer version better?
 * Answer: It satisfies the open/closed principle. The simulation logic remains entirely agnostic to specific plugin functionality, preventing continuous structural alterations to `simulation.cpp` when expanding the core behaviors.
 */

#include "simulation.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

namespace {
bool parseOpcode(const std::string &opStr, opcode_t &opcode) {
    const int NUM_OPCODES = 11;
    for (int i = 0; i < NUM_OPCODES; ++i) {
        if (opStr == opName[i]) {
            opcode = static_cast<opcode_t>(i);
            return true;
        }
    }
    return false;
}

bool parseInstructionLine(species_t &species, const std::string &firstWord,
                          std::stringstream &lineStream) {
    if (firstWord == "plugin") {
        if (species.programSize > 0) {
            std::cout << "Error: Instruction plugin is not recognized!\n";
            return false;
        }
        std::string pName;
        lineStream >> pName;
        if (findPlugin(pName) == nullptr) {
            std::cout << "Error: Plugin " << pName << " is not registered!\n";
            return false;
        }
        species.pluginNames[species.numPlugins++] = pName;
    } else {
        opcode_t opcode = opcode_t::HOP;
        if (!parseOpcode(firstWord, opcode)) {
            std::cout << "Error: Instruction " << firstWord << " is not recognized!\n";
            return false;
        }
        if (species.programSize >= MAXPROGRAM) {
            std::cout << "Error: Too many instructions for species " << species.name << "!\n";
            std::cout << "Maximal number of instructions is " << MAXPROGRAM << ".\n";
            return false;
        }

        instruction_t inst;
        inst.op = opcode;
        inst.address = 0;
        inst.pluginSlot = 0;

        if (opcode == opcode_t::IFPLUGIN) {
            lineStream >> inst.pluginSlot >> inst.address;
        } else if (opcode == opcode_t::CALLPLUGIN ||
                   (opcode != opcode_t::HOP && opcode != opcode_t::LEFT &&
                    opcode != opcode_t::RIGHT && opcode != opcode_t::INFECT)) {
            lineStream >> inst.address;
        }
        species.program[species.programSize++] = inst;
    }
    return true;
}

bool parseProgramFile(species_t &sp, const std::string &spPath) {
    std::ifstream spFs(spPath);
    if (!spFs) {
        std::cout << "Error: Cannot open file " << spPath << "!\n";
        return false;
    }

    std::string line;
    while (std::getline(spFs, line)) {
        line.erase(std::remove(line.begin(), line.end(), '\r'), line.end());
        if (line.empty()) {
            break;
        }

        std::stringstream lineStream(line);
        std::string firstWord;
        lineStream >> firstWord;
        if (firstWord.empty()) {
            break;
        }

        if (!parseInstructionLine(sp, firstWord, lineStream)) {
            return false;
        }
    }
    return true;
}

bool loadAllSpecies(world_t &world, const std::string &speciesFile) {
    std::ifstream summaryFs(speciesFile);
    if (!summaryFs) {
        std::cout << "Error: Cannot open file " << speciesFile << "!\n";
        return false;
    }

    std::string directory;
    if (!std::getline(summaryFs, directory)) {
        return false;
    }
    directory.erase(std::remove(directory.begin(), directory.end(), '\r'), directory.end());

    std::string spName;
    while (std::getline(summaryFs, spName)) {
        spName.erase(std::remove(spName.begin(), spName.end(), '\r'), spName.end());
        if (spName.empty()) {
            continue;
        }

        if (world.numSpecies >= MAXSPECIES) {
            std::cout << "Error: Too many species!\n";
            std::cout << "Maximal number of species is " << MAXSPECIES << ".\n";
            return false;
        }

        const std::string spPath = std::string(directory).append("/").append(spName);
        species_t &newSpecies = world.species[world.numSpecies++];
        newSpecies.name = spName;
        newSpecies.programSize = 0;
        newSpecies.numPlugins = 0;

        if (!parseProgramFile(newSpecies, spPath)) {
            return false;
        }
    }
    return true;
}

bool addCreatureToWorld(world_t &world, const std::string &wSpName,
                        const std::string &wDir, int row, int col) {
    if (world.numCreatures >= MAXCREATURES) {
        std::cout << "Error: Too many creatures!\n";
        std::cout << "Maximal number of creatures is " << MAXCREATURES << ".\n";
        return false;
    }

    species_t *targetSp = nullptr;
    for (unsigned int i = 0; i < world.numSpecies; ++i) {
        if (world.species[i].name == wSpName) {
            targetSp = &world.species[i];
            break;
        }
    }
    if (targetSp == nullptr) {
        std::cout << "Error: Species " << wSpName << " not found!\n";
        return false;
    }

    direction_t dir = direction_t::EAST;
    if (wDir == "east") {
        dir = direction_t::EAST;
    } else if (wDir == "south") {
        dir = direction_t::SOUTH;
    } else if (wDir == "west") {
        dir = direction_t::WEST;
    } else if (wDir == "north") {
        dir = direction_t::NORTH;
    } else {
        std::cout << "Error: Direction " << wDir << " is not recognized!\n";
        return false;
    }

    if (row < 0 || row >= static_cast<int>(world.grid.height) ||
        col < 0 || col >= static_cast<int>(world.grid.width)) {
        std::cout << "Error: Creature (" << wSpName << " " << wDir << " " << row << " " << col
                  << ") is out of bound!\n";
        std::cout << "The grid size is " << world.grid.height << "-by-" << world.grid.width << ".\n";
        return false;
    }

    if (world.grid.squares[row][col] != nullptr) {
        const creature_t *other = world.grid.squares[row][col];
        std::cout << "Error: Creature (" << wSpName << " " << wDir << " " << row << " " << col
                  << ") overlaps with creature (" << other->species->name << " "
                  << directName[static_cast<int>(other->direction)] << " "
                  << other->location.r << " " << other->location.c << ")!\n";
        return false;
    }

    creature_t &newCreature = world.creatures[world.numCreatures++];
    newCreature.species = targetSp;
    newCreature.direction = dir;
    newCreature.location.r = row;
    newCreature.location.c = col;
    newCreature.programID = 1;
    world.grid.squares[row][col] = &newCreature;

    return true;
}

bool parseWorldFile(world_t &world, const std::string &worldFile) {
    std::ifstream worldFs(worldFile);
    if (!worldFs) {
        std::cout << "Error: Cannot open file " << worldFile << "!\n";
        return false;
    }

    if (!(worldFs >> world.grid.height)) {
        return false;
    }
    if (world.grid.height < 1 || world.grid.height > MAXHEIGHT) {
        std::cout << "Error: The grid height is illegal!\n";
        return false;
    }

    if (!(worldFs >> world.grid.width)) {
        return false;
    }
    if (world.grid.width < 1 || world.grid.width > MAXWIDTH) {
        std::cout << "Error: The grid width is illegal!\n";
        return false;
    }

    for (unsigned int r = 0; r < world.grid.height; ++r) {
        for (unsigned int c = 0; c < world.grid.width; ++c) {
            world.grid.squares[r][c] = nullptr;
        }
    }

    std::string wSpName;
    std::string wDir;
    int row = 0;
    int col = 0;
    while (worldFs >> wSpName >> wDir >> row >> col) {
        if (!addCreatureToWorld(world, wSpName, wDir, row, col)) {
            return false;
        }
    }

    return true;
}

bool evaluateCondition(const creature_t &creature, const grid_t &grid, const instruction_t &inst) {
    const point_t targetPos = adjacentPoint(creature.location, creature.direction);
    switch (inst.op) {
        case opcode_t::IFEMPTY:
            return isInsideGrid(grid, targetPos) && getCreature(grid, targetPos) == nullptr;
        case opcode_t::IFENEMY: {
            const creature_t *target = getCreature(grid, targetPos);
            return isInsideGrid(grid, targetPos) && target != nullptr &&
                   target->species != creature.species;
        }
        case opcode_t::IFSAME: {
            const creature_t *target = getCreature(grid, targetPos);
            return isInsideGrid(grid, targetPos) && target != nullptr &&
                   target->species == creature.species;
        }
        case opcode_t::IFWALL:
            return !isInsideGrid(grid, targetPos);
        case opcode_t::IFPLUGIN: {
            const std::string pName = creature.species->pluginNames[inst.pluginSlot];
            const plugin_entry_t *plugin{findPlugin(pName)};
            return plugin != nullptr && plugin->sensor != nullptr && plugin->sensor(creature, grid);
        }
        default:
            return false;
    }
}

bool processInstruction(creature_t &creature, grid_t &grid,
                               bool verbose, std::string &lastActionStr) {
    const instruction_t inst = creature.species->program[creature.programID - 1];

    if (verbose) {
        std::cout << "Instruction " << creature.programID << ": " << opName[static_cast<int>(inst.op)];
        if (inst.op == opcode_t::IFPLUGIN) {
            std::cout << " " << inst.pluginSlot << " " << inst.address;
        } else if (inst.op != opcode_t::HOP && inst.op != opcode_t::LEFT &&
                   inst.op != opcode_t::RIGHT && inst.op != opcode_t::INFECT) {
            std::cout << " " << inst.address;
        }
        std::cout << "\n";
    }

    bool isAction = false;
    lastActionStr = opName[static_cast<int>(inst.op)];

    switch (inst.op) {
        case opcode_t::HOP: {
            const point_t targetPos = adjacentPoint(creature.location, creature.direction);
            if (isInsideGrid(grid, targetPos) && getCreature(grid, targetPos) == nullptr) {
                grid.squares[creature.location.r][creature.location.c] = nullptr;
                creature.location = targetPos;
                grid.squares[targetPos.r][targetPos.c] = &creature;
            }
            creature.programID++;
            isAction = true;
            break;
        }
        case opcode_t::LEFT:
            creature.direction = leftFrom(creature.direction);
            creature.programID++;
            isAction = true;
            break;
        case opcode_t::RIGHT:
            creature.direction = rightFrom(creature.direction);
            creature.programID++;
            isAction = true;
            break;
        case opcode_t::INFECT: {
            const point_t targetPos = adjacentPoint(creature.location, creature.direction);
            if (isInsideGrid(grid, targetPos)) {
                creature_t *target = getCreature(grid, targetPos);
                if (target != nullptr && target->species != creature.species) {
                    target->species = creature.species;
                    target->programID = 1;
                }
            }
            creature.programID++;
            isAction = true;
            break;
        }
        case opcode_t::CALLPLUGIN: {
            const std::string &pName = creature.species->pluginNames[inst.address];
            const plugin_entry_t *plugin = findPlugin(pName);
            if (plugin != nullptr && plugin->action != nullptr) {
                plugin->action(creature, grid);
            }
            lastActionStr += " " + std::to_string(inst.address);
            creature.programID++;
            isAction = true;
            break;
        }
        case opcode_t::IFEMPTY:
        case opcode_t::IFENEMY:
        case opcode_t::IFSAME:
        case opcode_t::IFWALL:
        case opcode_t::IFPLUGIN:
            if (evaluateCondition(creature, grid, inst)) {
                creature.programID = inst.address;
            } else {
                creature.programID++;
            }
            break;
        case opcode_t::GO:
            creature.programID = inst.address;
            break;
    }
    return isAction;
}
}  // namespace

void printGrid(const grid_t &grid) {
    for (unsigned int r = 0; r < grid.height; ++r) {
        for (unsigned int c = 0; c < grid.width; ++c) {
            const creature_t *creaturePtr = grid.squares[r][c];
            if (creaturePtr != nullptr) {
                std::cout << creaturePtr->species->name.substr(0, 2) << "_"
                          << directShortName[static_cast<int>(creaturePtr->direction)] << " ";
            } else {
                std::cout << "____ ";
            }
        }
        std::cout << "\n";
    }
}

bool initWorld(world_t &world, const std::string &speciesFile, const std::string &worldFile) {
    world.numSpecies = 0;
    world.numCreatures = 0;
    world.grid.height = 0;
    world.grid.width = 0;

    if (!loadAllSpecies(world, speciesFile)) {
        return false;
    }

    if (!parseWorldFile(world, worldFile)) {
        return false;
    }

    return true;
}

void simulateCreature(creature_t &creature, grid_t &grid, bool verbose,
                      std::string &lastActionStr) {while (true) {
        if (processInstruction(creature, grid, verbose, lastActionStr)) {
            break;
        }
    }
}

void runSimulation(world_t &world, int rounds, bool verbose) {
    std::cout << "Initial state\n";
    printGrid(world.grid);
    for (int r = 1; r <= rounds; ++r) {
        std::cout << "\nRound " << r << "\n";
        for (unsigned int i = 0; i < world.numCreatures; ++i) {
            creature_t &currCreature = world.creatures[i];
            std::cout << "Creature (" << currCreature.species->name << " "
                      << directName[static_cast<int>(currCreature.direction)] << " "
                      << currCreature.location.r << " " << currCreature.location.c
                      << ") takes action:";

            if (verbose) {
                std::cout << "\n";
                std::string dummy;
                simulateCreature(currCreature, world.grid, true, dummy);
                printGrid(world.grid);
            } else {
                std::string actionStr;
                simulateCreature(currCreature, world.grid, false, actionStr);
                std::cout << " " << actionStr << "\n";
            }
        }
        if (!verbose) {
            printGrid(world.grid);
        }
    }
}
