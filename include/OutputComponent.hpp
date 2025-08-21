/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Tue, Mar, 2025                                                     *
 * Title           - B-OOP-400-BAR-4-1-tekspice-candela.garcia-rueda                    *
 * Description     -                                                                    *
 *     OutputComponent                                                                  *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ *
 *                                                                                      *
 *             ███████╗██████╗ ██╗████████╗███████╗ ██████╗██╗  ██╗                     *
 *             ██╔════╝██╔══██╗██║╚══██╔══╝██╔════╝██╔════╝██║  ██║                     *
 *             █████╗  ██████╔╝██║   ██║   █████╗  ██║     ███████║                     *
 *             ██╔══╝  ██╔═══╝ ██║   ██║   ██╔══╝  ██║     ██╔══██║                     *
 *             ███████╗██║     ██║   ██║   ███████╗╚██████╗██║  ██║                     *
 *             ╚══════╝╚═╝     ╚═╝   ╚═╝   ╚══════╝ ╚═════╝╚═╝  ╚═╝                     *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ */

#ifndef OUTPUTCOMPONENT_HPP
    #define OUTPUTCOMPONENT_HPP

    #include "AComponent.hpp"

namespace nts {
    class OutputComponent : public AComponent {
    public:
        OutputComponent();
        Tristate compute(std::size_t pin) override;
        void simulate(std::size_t tick) override;
    };
}

#endif /* !OUTPUTCOMPONENT_HPP */
