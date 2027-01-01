#pragma once

struct SimConfig {
    float world_width = 1280.0f;
    float world_height = 720.0f;

    float viscosity = 2.5f;
    float max_speed = 300.0f;
    float wall_bounce = 0.5f;
    float fixed_dt = 1.0f / 60.0f;

    int initial_cells = 100;
    float default_radius = 8.0f;

    bool fast_forward = false;
    int fast_forward_steps = 50;
};