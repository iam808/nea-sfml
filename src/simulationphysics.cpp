#include "simulationphysics.hpp"
#include <algorithm>
#include <cmath>
#include <random>

SimulationScene::SimulationScene(const SimConfig& cfg) : config(cfg) {
    spawn_population(config.initial_cells);
}

void SimulationScene::spawn_population(int count) {
    cells.clear();
    cells.reserve(count);

    std::mt19937 rng(42);
    std::uniform_real_distribution<float> dist_x(config.default_radius, config.world_width - config.default_radius);
    std::uniform_real_distribution<float> dist_y(config.default_radius, config.world_height - config.default_radius);
    std::uniform_real_distribution<float> dist_angle(0.0f, 6.283185f);

    for (int i = 0; i < count; ++i) {
        Cell c;
        c.pos = { dist_x(rng), dist_y(rng) };
        c.radius = config.default_radius;
        c.angle = dist_angle(rng);
        c.brain_index = i;
        cells.push_back(c);
    }
}

void SimulationScene::step() {
    const float dt = config.fixed_dt;
    const float drag = std::max(0.0f, 1.0f - (config.viscosity * dt));
    const float max_speed_sq = config.max_speed * config.max_speed;

    for (auto& c : cells) {
        // Placeholder for NEAT Phenotype forward pass
        float thrust = 40.0f;
        sf::Vector2f forward(std::cos(c.angle), std::sin(c.angle));
        c.vel += forward * (thrust * dt);

        c.vel *= drag;

        float speed_sq = c.vel.x * c.vel.x + c.vel.y * c.vel.y;
        if (speed_sq > max_speed_sq) {
            float scale = config.max_speed / std::sqrt(speed_sq);
            c.vel *= scale;
        }

        c.pos += c.vel * dt;
        resolve_bounds(c);
    }

    resolve_collisions();
}

void SimulationScene::resolve_bounds(Cell& c) const {
    if (c.pos.x - c.radius < 0.0f) {
        c.pos.x = c.radius;
        c.vel.x = -c.vel.x * config.wall_bounce;
    }
    else if (c.pos.x + c.radius > config.world_width) {
        c.pos.x = config.world_width - c.radius;
        c.vel.x = -c.vel.x * config.wall_bounce;
    }

    if (c.pos.y - c.radius < 0.0f) {
        c.pos.y = c.radius;
        c.vel.y = -c.vel.y * config.wall_bounce;
    }
    else if (c.pos.y + c.radius > config.world_height) {
        c.pos.y = config.world_height - c.radius;
        c.vel.y = -c.vel.y * config.wall_bounce;
    }
}

void SimulationScene::resolve_collisions() {
    const size_t n = cells.size();
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = i + 1; j < n; ++j) {
            sf::Vector2f diff = cells[j].pos - cells[i].pos;
            float dist_sq = diff.x * diff.x + diff.y * diff.y;
            float min_dist = cells[i].radius + cells[j].radius;

            if (dist_sq < min_dist * min_dist && dist_sq > 0.0001f) {
                float dist = std::sqrt(dist_sq);
                sf::Vector2f normal = diff / dist;
                float overlap = (min_dist - dist) * 0.5f;

                cells[i].pos -= normal * overlap;
                cells[j].pos += normal * overlap;
            }
        }
    }
}