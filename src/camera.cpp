#include "camera.hpp"

#include <algorithm>
#include <cmath>

void clamp_camera_to_bounds(Camera2D& cam) {
    sf::Vector2f center = cam.view.getCenter();
    const sf::Vector2f view_size = cam.view.getSize();
    const float half_w = view_size.x * 0.5f;
    const float half_h = view_size.y * 0.5f;

    const float left = cam.world_bounds.position.x;
    const float top = cam.world_bounds.position.y;
    const float right = left + cam.world_bounds.size.x;
    const float bottom = top + cam.world_bounds.size.y;

    if (view_size.x >= cam.world_bounds.size.x) {
        center.x = left + cam.world_bounds.size.x * 0.5f;
    }
    else {
        center.x = std::clamp(center.x, left + half_w, right - half_w);
    }

    if (view_size.y >= cam.world_bounds.size.y) {
        center.y = top + cam.world_bounds.size.y * 0.5f;
    }
    else {
        center.y = std::clamp(center.y, top + half_h, bottom - half_h);
    }

    cam.view.setCenter(center);
}

void reset_camera(Camera2D& cam, const sf::Vector2u& window_size) {
    cam.zoom_level = cam.default_zoom;
    cam.view.setSize({
        static_cast<float>(window_size.x) * cam.zoom_level,
        static_cast<float>(window_size.y) * cam.zoom_level
        });
    cam.view.setCenter(cam.default_center);
    clamp_camera_to_bounds(cam);
}

void update_camera_pan(Camera2D& cam, float frame_dt) {
    sf::Vector2f move{ 0.0f, 0.0f };

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        move.y -= 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        move.y += 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        move.x -= 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        move.x += 1.0f;
    }

    if (move.x == 0.0f && move.y == 0.0f) {
        return;
    }

    if (move.x != 0.0f && move.y != 0.0f) {
        constexpr float INV_SQRT2 = 0.70710678f;
        move.x *= INV_SQRT2;
        move.y *= INV_SQRT2;
    }

    const float effective_speed = cam.pan_speed * cam.zoom_level;
    cam.view.move(move * effective_speed * frame_dt);
    clamp_camera_to_bounds(cam);
}

void handle_camera_wheel(Camera2D& cam, const sf::RenderWindow& window,
    const sf::Event::MouseWheelScrolled& wheel) {
    if (wheel.wheel != sf::Mouse::Wheel::Vertical || wheel.delta == 0.0f) {
        return;
    }

    constexpr float ZOOM_STEP = 0.88f;
    const float factor = (wheel.delta > 0.0f)
        ? std::pow(ZOOM_STEP, wheel.delta)
        : std::pow(1.0f / ZOOM_STEP, -wheel.delta);

    const float old_zoom = cam.zoom_level;
    const float new_zoom = std::clamp(old_zoom * factor, cam.min_zoom, cam.max_zoom);
    const float applied_factor = new_zoom / old_zoom;

    if (applied_factor == 1.0f) {
        return;
    }

    const sf::Vector2i pixel_pos{
        static_cast<int>(wheel.position.x),
        static_cast<int>(wheel.position.y)
    };

    const sf::Vector2f before_world = window.mapPixelToCoords(pixel_pos, cam.view);
    cam.view.zoom(applied_factor);
    cam.zoom_level = new_zoom;

    const sf::Vector2f after_world = window.mapPixelToCoords(pixel_pos, cam.view);
    cam.view.move(before_world - after_world);
    clamp_camera_to_bounds(cam);
}