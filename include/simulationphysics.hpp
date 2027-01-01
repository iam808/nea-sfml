#pragma once
#include "simulationconfig.hpp"
#include "cell.hpp"
#include <vector>

class SimulationScene {
public:
    SimConfig config;
    std::vector<Cell> cells;

    explicit SimulationScene(const SimConfig& cfg);

    void spawn_population(int count);
    void step();

private:
    void resolve_bounds(Cell& c) const;
    void resolve_collisions();


};