#pragma once

#include <SFML/Graphics.hpp>

struct Camera2D {
    sf::View view;
    sf::FloatRect world_bounds{ { 0.0f, 0.0f },{ 2000.0f, 2000.0f } };
    sf::Vector2f default_center{ 1000.0f, 1000.0f };
    float default_zoom{ 1.0f };

    float pan_speed{ 450.0f };
    float zoom_level{ 1.0f };
    float min_zoom{ 0.2f };
    float max_zoom{ 5.0f };
};

void clamp_camera_to_bounds(Camera2D& cam);
void reset_camera(Camera2D& cam, const sf::Vector2u& window_size);
void update_camera_pan(Camera2D& cam, float frame_dt);
void handle_camera_wheel(Camera2D& cam, const sf::RenderWindow& window,
    const sf::Event::MouseWheelScrolled& wheel);