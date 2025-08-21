/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Tue, Mar, 2025                                                     *
 * Title           - B-OOP-400-BAR-4-1-tekspice-candela.garcia-rueda                    *
 * Description     -                                                                    *
 *     ClockComponent                                                                   *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ *
 *                                                                                      *
 *         ░        ░       ░░        ░        ░        ░░      ░░  ░░░░  ░             *
 *         ▒  ▒▒▒▒▒▒▒  ▒▒▒▒  ▒▒▒▒  ▒▒▒▒▒▒▒  ▒▒▒▒  ▒▒▒▒▒▒▒  ▒▒▒▒  ▒  ▒▒▒▒  ▒             *
 *         ▓      ▓▓▓       ▓▓▓▓▓  ▓▓▓▓▓▓▓  ▓▓▓▓      ▓▓▓  ▓▓▓▓▓▓▓        ▓             *
 *         █  ███████  ██████████  ███████  ████  ███████  ████  █  ████  █             *
 *         █        █  ███████        ████  ████        ██      ██  ████  █             *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ */

#include "ClockComponent.hpp"

namespace nts {
    ClockComponent::ClockComponent() : value(Tristate::UNDEFINED), firstTick(true) {}

    void ClockComponent::simulate(std::size_t /*tick*/) {
        if (value == Tristate::UNDEFINED)
            return;
        if (firstTick) {
            firstTick = false;
        } else {
            value = (value == Tristate::TRUE) ? Tristate::FALSE : Tristate::TRUE;
        }
    }

    Tristate ClockComponent::compute(std::size_t /*pin*/) {
        return value;
    }

    void ClockComponent::setValue(Tristate newValue) {
        value = newValue;
    }
}
