/*
 * Critical Thinking:
 * What is the contract (interface) that every action plugin must satisfy?
 * Answer: Every action plugin must match the signature `void (*action_fn_t)(creature_t &creature, grid_t &grid)`. It operates purely on the state of the active creature and the grid structure.
 * Why is it defined at this layer rather than in simulation.h?
 * Answer: Plugins define foundational world mechanics (physics, movement, perception). Defining them in Layer 2 correctly places them below the simulation execution loop, enforcing that the engine provides mechanics without controlling turn order or file I/O.
 */

#include "world_engine.h"

#include <string>

namespace {
unsigned int numRegisteredPlugins = 0;
plugin_entry_t pluginRegistry[MAX_PLUGIN_TYPES];

bool surroundedPlugin(const creature_t &creature, const grid_t &grid) {
    for (int d = 0; d < 4; ++d) {
        const point_t adjPt = adjacentPoint(creature.location, static_cast<direction_t>(d));
        if (isInsideGrid(grid, adjPt) && getCreature(grid, adjPt) == nullptr) {
            return false;
        }
    }
    return true;
}

void leapPlugin(creature_t &creature, grid_t &grid) {
    const point_t pos1 = adjacentPoint(creature.location, creature.direction);
    if (isInsideGrid(grid, pos1) && getCreature(grid, pos1) == nullptr) {
        const point_t pos2 = adjacentPoint(pos1, creature.direction);
        grid.squares[creature.location.r][creature.location.c] = nullptr;
        if (isInsideGrid(grid, pos2) && getCreature(grid, pos2) == nullptr) {
            creature.location = pos2;
        } else {
            creature.location = pos1;
        }
        grid.squares[creature.location.r][creature.location.c] = &creature;
    }
}
}  // namespace

void initPluginRegistry() {
    numRegisteredPlugins = 0;
    pluginRegistry[numRegisteredPlugins++] = {"surrounded", surroundedPlugin, nullptr};
    pluginRegistry[numRegisteredPlugins++] = {"leap", nullptr, leapPlugin};
}

plugin_entry_t *findPlugin(const std::string &name) {
    for (unsigned int i = 0; i < numRegisteredPlugins; ++i) {
        if (pluginRegistry[i].name == name) {
            return &pluginRegistry[i];
        }
    }
    return nullptr;
}

point_t adjacentPoint(point_t pt, direction_t dir) {
    switch (dir) {
        case direction_t::EAST:  pt.c++; break;
        case direction_t::SOUTH: pt.r++; break;
        case direction_t::WEST:  pt.c--; break;
        case direction_t::NORTH: pt.r--; break;
    }
    return pt;
}

bool isInsideGrid(const grid_t &grid, point_t pt) {
    return pt.r >= 0 && pt.r < static_cast<int>(grid.height) &&
           pt.c >= 0 && pt.c < static_cast<int>(grid.width);
}

creature_t *getCreature(const grid_t &grid, point_t pt) {
    if (!isInsideGrid(grid, pt)) {
        return nullptr;
    }
    return grid.squares[pt.r][pt.c];
}

direction_t leftFrom(direction_t dir) {
    return static_cast<direction_t>((static_cast<uint8_t>(dir) + 3) % 4);
}

direction_t rightFrom(direction_t dir) {
    return static_cast<direction_t>((static_cast<uint8_t>(dir) + 1) % 4);
}
