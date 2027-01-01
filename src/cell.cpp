#include "cell.hpp"
#include <format>
#include <utility>

namespace CellObjects {

    //  Part 
    Part::Part(float size, float x_pos, float y_pos, int orientation, int priority)
        : size(size), x_pos(x_pos), y_pos(y_pos), orientation(orientation), priority(priority) {
    }

    std::string Part::get_dna() const {
        std::string dna = std::format(
            "part#{}/{}/{}/{}/{}/|",
            size, x_pos, y_pos, priority, orientation
        );
        std::cout << dna << '\n';
        return dna;
    }

    //  SensoryPart 
    SensoryPart::SensoryPart(float size, float x_pos, float y_pos, int orientation, int priority,
        float sense_radius, float sense_strength)
        : Part(size, x_pos, y_pos, orientation, priority),
        sense_radius(sense_radius),
        sense_strength(sense_strength) {
    }

    std::string SensoryPart::get_dna() const {
        std::string dna = std::format(
            "sensor#{}/{}/{}/{}/{}/{}/{}/|",
            size, x_pos, y_pos, priority, orientation, sense_radius, sense_strength
        );
        std::cout << dna << '\n';
        return dna;
    }

    //  EyePart 
    EyePart::EyePart(float size, float x_pos, float y_pos, int orientation, int priority,
        float sense_radius, float sense_strength, int resolution, int fov)
        : SensoryPart(size, x_pos, y_pos, orientation, priority, sense_radius, sense_strength),
        resolution(resolution),
        fov(fov) {
    }

    std::string EyePart::get_dna() const {
        std::string dna = std::format(
            "eye#{}/{}/{}/{}/{}/{}/{}/{}/{}/|",
            size, x_pos, y_pos, priority, orientation, sense_radius, sense_strength, resolution, fov
        );
        std::cout << dna << '\n';
        return dna;
    }

    //  EarPart 
    EarPart::EarPart(float size, float x_pos, float y_pos, int orientation, int priority,
        float sense_radius, float sense_strength, float range)
        : SensoryPart(size, x_pos, y_pos, orientation, priority, sense_radius, sense_strength),
        range(range) {
    }

    std::string EarPart::get_dna() const {
        std::string dna = std::format(
            "ear#{}/{}/{}/{}/{}/{}/{}/|",
            size, x_pos, y_pos, priority, orientation, sense_radius, sense_strength
        );
        std::cout << dna << '\n';
        return dna;
    }

    //  NosePart 
    NosePart::NosePart(float size, float x_pos, float y_pos, int orientation, int priority,
        float sense_radius, float sense_strength)
        : SensoryPart(size, x_pos, y_pos, orientation, priority, sense_radius, sense_strength) {
    }

    std::string NosePart::get_dna() const {
        std::string dna = std::format(
            "nose#{}/{}/{}/{}/{}/{}/{}/|",
            size, x_pos, y_pos, priority, orientation, sense_radius, sense_strength
        );
        std::cout << dna << '\n';
        return dna;
    }

    //  MotorPart 
    MotorPart::MotorPart(float size, float x_pos, float y_pos, int orientation, int priority)
        : Part(size, x_pos, y_pos, orientation, priority) {
    }

    //  RudderPart 
    RudderPart::RudderPart(float size, float x_pos, float y_pos, int orientation, int priority,
        float influence, int abs_angle)
        : MotorPart(size, x_pos, y_pos, orientation, priority),
        influence(influence),
        abs_angle(abs_angle) {
    }

    //  FlagellaPart 
    FlagellaPart::FlagellaPart(float size, float x_pos, float y_pos, int orientation, int priority,
        float strength)
        : MotorPart(size, x_pos, y_pos, orientation, priority),
        strength(strength) {
    }

    //  Cell 
    Cell::Cell(float size) : size(size) {}

    void Cell::add_part(std::unique_ptr<Part> part) {
        attached_parts.push_back(std::move(part));
    }

} // namespace CellObjects

