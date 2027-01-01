#include "camera.hpp"
#include "neuralnetwork.hpp"
#include "simulationphysics.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <format>
#include <optional>
#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>

namespace { 

    constexpr float MAX_FRAME_DT = 0.25f;
    constexpr int MAX_STEPS_PER_FRAME = 5;

    bool try_load_hud_font(sf::Font& font) {
        static const std::array<std::filesystem::path, 7> candidates = {
            "C:/Windows/Fonts/consola.ttf",
            "C:/Windows/Fonts/arial.ttf",
            "C:/Windows/Fonts/segoeui.ttf",
            "/System/Library/Fonts/Menlo.ttc",
            "/System/Library/Fonts/Helvetica.ttc",
            "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
            "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
        };

        for (const auto& path : candidates) {
            if (font.openFromFile(path)) {
                return true;
            }
        }
        return false;
    }

    void render_world(sf::RenderWindow& window, const SimulationScene& scene) {
        sf::CircleShape cell_shape;
        cell_shape.setPointCount(24);
        cell_shape.setFillColor(sf::Color(90, 200, 140));

        // Heading indicator so cell orientation is easy to see
        sf::RectangleShape heading_line;
        heading_line.setFillColor(sf::Color(235, 245, 240));

        for (const Cell& cell : scene.cells) {
            cell_shape.setRadius(cell.radius);
            cell_shape.setOrigin({ cell.radius, cell.radius });
            cell_shape.setPosition(cell.pos);
            window.draw(cell_shape);

            const float line_length = cell.radius * 0.85f;
            heading_line.setSize({ line_length, 2.0f });
            heading_line.setOrigin({ 0.0f, 1.0f });
            heading_line.setPosition(cell.pos);
            heading_line.setRotation(sf::radians(cell.angle));
            window.draw(heading_line);
        }
    }

} // namespace - by opencode

int main() {
    SimConfig sim_config;
    sim_config.world_width = 2000.0f;
    sim_config.world_height = 2000.0f;
    sim_config.fixed_dt = 1.0f / 60.0f;

    SimulationScene simulation_scene(sim_config);

    sf::RenderWindow window(sf::VideoMode({ 1280, 720 }), "Alife Sim");
    // Cap rendering at 60 FPS (don't combine with setVerticalSyncEnabled).
    window.setFramerateLimit(60);
    const bool imgui_initialized = ImGui::SFML::Init(window);
    if (!imgui_initialized) {
        return 1;
    }
    sf::Clock clock;

    Camera2D camera;
    camera.view = window.getDefaultView();
    camera.world_bounds = { { 0.0f, 0.0f },{ sim_config.world_width, sim_config.world_height } };
    camera.default_center = { sim_config.world_width * 0.5f, sim_config.world_height * 0.5f };
    reset_camera(camera, window.getSize());

    Genome sample_genome(0, {}, {});
    sample_genome.m_neurons = {
        { 10, NeuronType::in },
        { 20, NeuronType::in },
        { 50, NeuronType::hidden },
        { 30, NeuronType::out }
    };
    sample_genome.m_links = {
        { 10, 50, 0.5f, true },
        { 20, 50, -0.4f, true },
        { 50, 30, 1.2f, true },
        { 20, 30, 0.9f, false }
    };
    Phenotype phenotype = GetPhenotypeFromGenome(sample_genome);
    (void)phenotype;

    sf::Font hud_font;
    const bool has_hud_font = try_load_hud_font(hud_font);
    sf::Text fps_text(hud_font, "FPS: --", 18);
    fps_text.setFillColor(sf::Color(235, 245, 240));
    fps_text.setPosition({ 12.0f, 10.0f });

    int fps_frames = 0;
    float fps_elapsed = 0.0f;
    float accumulator = 0.0f;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::R) {
                    reset_camera(camera, window.getSize());
                }
            }
            else if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
                handle_camera_wheel(camera, window, *wheel);
            }
            else if (const auto* resized = event->getIf<sf::Event::Resized>()) {
                camera.view.setSize({
                    static_cast<float>(resized->size.x) * camera.zoom_level,
                    static_cast<float>(resized->size.y) * camera.zoom_level
                    });
                clamp_camera_to_bounds(camera);
            }
        }

        const float raw_dt = clock.restart().asSeconds();
        const float frame_dt = std::min(raw_dt, MAX_FRAME_DT);
        const sf::Time imgui_dt = sf::seconds(frame_dt);
        ImGui::SFML::Update(window, imgui_dt);

        ImGui::Begin("Simulation Config");
        ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
        ImGui::SliderFloat("Viscosity", &simulation_scene.config.viscosity, 0.0f, 10.0f);
        ImGui::SliderFloat("Max Speed", &simulation_scene.config.max_speed, 10.0f, 1000.0f);
        ImGui::SliderFloat("Wall Bounce", &simulation_scene.config.wall_bounce, 0.0f, 1.0f);
        ImGui::SliderFloat("Fixed DT", &simulation_scene.config.fixed_dt, 1.0f / 240.0f, 1.0f / 15.0f, "%.4f");
        ImGui::SliderFloat("Cell Radius", &simulation_scene.config.default_radius, 2.0f, 32.0f);
        if (ImGui::SliderInt("Initial Cells", &simulation_scene.config.initial_cells, 1, 500)) {
            simulation_scene.spawn_population(simulation_scene.config.initial_cells);
        }
        if (ImGui::Button("Respawn")) {
            simulation_scene.spawn_population(simulation_scene.config.initial_cells);
        }
        ImGui::Checkbox("Fast Forward", &simulation_scene.config.fast_forward);
        if (simulation_scene.config.fast_forward) {
            ImGui::SliderInt("FF Steps", &simulation_scene.config.fast_forward_steps, 1, 200);
        }
        ImGui::End();

        ++fps_frames;
        fps_elapsed += raw_dt;
        if (fps_elapsed >= 0.5f) {
            const int fps = static_cast<int>(std::round(fps_frames / fps_elapsed));
            fps_text.setString(std::format("FPS: {}", fps));
            fps_frames = 0;
            fps_elapsed = 0.0f;
        }

        update_camera_pan(camera, frame_dt);

        accumulator += frame_dt;
        const int max_steps = simulation_scene.config.fast_forward
            ? simulation_scene.config.fast_forward_steps
            : MAX_STEPS_PER_FRAME;
        int steps = 0;
        while (accumulator >= simulation_scene.config.fixed_dt && steps < max_steps) {
            simulation_scene.step();
            accumulator -= simulation_scene.config.fixed_dt;
            ++steps;
        }
        // Discard backlog if we can't keep up, so physics never spirals out of control.
        accumulator = std::min(accumulator, simulation_scene.config.fixed_dt);

        window.clear(sf::Color(15, 20, 28));
        window.setView(camera.view);
        render_world(window, simulation_scene);

        window.setView(window.getDefaultView());
        if (has_hud_font) {
            window.draw(fps_text);
        }
        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();
    return 0;
}