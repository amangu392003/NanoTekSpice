/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Tue, Mar, 2025                                                     *
 * Title           - B-OOP-400-BAR-4-1-tekspice-candela.garcia-rueda                    *
 * Description     -                                                                    *
 *     OrComponent                                                                      *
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

#include "OrComponent.hpp"

namespace nts {
    OrComponent::OrComponent() : AComponent() {}

    Tristate OrComponent::compute(std::size_t /*pin*/) {
        Tristate a = getLink(1);
        Tristate b = getLink(2);

        if (a == Tristate::TRUE || b == Tristate::TRUE)
            return Tristate::TRUE;
        if (a == Tristate::FALSE && b == Tristate::FALSE)
            return Tristate::FALSE;
        return Tristate::UNDEFINED;
    }

    void OrComponent::simulate(std::size_t /*tick*/) {}
}
