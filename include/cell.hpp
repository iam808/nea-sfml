#pragma once

#include <SFML/System/Vector2.hpp>

#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace CellObjects { // Adapted from my original cell.h file which was used in the first version of this project in Unity. (hence the namespace)

    class Part {
    public:
        float size{ 0.0f };
        float x_pos{ 0.0f };
        float y_pos{ 0.0f };
        int orientation{ 0 };

        float world_x_pos{ 0.0f };
        float world_y_pos{ 0.0f };
        float world_rotation{ 0.0f };

        int priority{ 0 };

        Part(float size, float x_pos, float y_pos, int orientation, int priority);
        virtual ~Part() = default;

        virtual std::string get_dna() const;
    };

    class SensoryPart : public Part {
    public:
        float sense_radius{ 0.0f };
        float sense_strength{ 0.0f };

        SensoryPart(float size, float x_pos, float y_pos, int orientation, int priority,
            float sense_radius, float sense_strength);

        std::string get_dna() const override;
    };

    class EyePart : public SensoryPart {
    public:
        int resolution{ 0 };
        int fov{ 0 };

        EyePart(float size, float x_pos, float y_pos, int orientation, int priority,
            float sense_radius, float sense_strength, int resolution, int fov);

        std::string get_dna() const override;
    };

    class EarPart : public SensoryPart {
    public:
        float range{ 0.0f };

        EarPart(float size, float x_pos, float y_pos, int orientation, int priority,
            float sense_radius, float sense_strength, float range);

        std::string get_dna() const override;
    };

    class NosePart : public SensoryPart {
    public:
        NosePart(float size, float x_pos, float y_pos, int orientation, int priority,
            float sense_radius, float sense_strength);

        std::string get_dna() const override;
    };

    class MotorPart : public Part {
    public:
        MotorPart(float size, float x_pos, float y_pos, int orientation, int priority);
    };

    class RudderPart : public MotorPart {
    public:
        float influence{ 0.0f };
        int abs_angle{ 0 };

        RudderPart(float size, float x_pos, float y_pos, int orientation, int priority,
            float influence, int abs_angle);
    };

    class FlagellaPart : public MotorPart {
    public:
        float strength{ 0.0f };

        FlagellaPart(float size, float x_pos, float y_pos, int orientation, int priority,
            float strength);
    };

    class Cell {
    public:
        float size{ 0.0f };
        std::vector<std::unique_ptr<Part>> attached_parts;

        Cell() = default;
        explicit Cell(float size);

        void add_part(std::unique_ptr<Part> part);
    };

} // namespace CellObjects

// Lightweight physics cell used by SimulationScene.
struct Cell {
    sf::Vector2f pos{ 0.0f, 0.0f };
    sf::Vector2f vel{ 0.0f, 0.0f };
    float radius{ 8.0f };
    float angle{ 0.0f };
    int brain_index{ -1 };
};
