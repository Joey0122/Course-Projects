#ifndef WORLD_ENGINE_H
#define WORLD_ENGINE_H

#include <string>

#include "world_type.h"

typedef bool (*sensor_fn_t)(const creature_t &creature, const grid_t &grid);
typedef void (*action_fn_t)(creature_t &creature, grid_t &grid);

struct plugin_entry_t {
    std::string name;
    sensor_fn_t sensor{};
    action_fn_t action{};
};

void initPluginRegistry();
plugin_entry_t *findPlugin(const std::string &name);

point_t adjacentPoint(point_t pt, direction_t dir);
bool isInsideGrid(const grid_t &grid, point_t pt);
creature_t *getCreature(const grid_t &grid, point_t pt);
direction_t leftFrom(direction_t dir);
direction_t rightFrom(direction_t dir);

#endif
