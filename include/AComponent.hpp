/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Fri, Feb, 2025                                                     *
 * Title           - nanotek                                                            *
 * Description     -                                                                    *
 *     AComponent                                                                       *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ *
 *                                                                                      *
 *             ███████╗██████╗ ██╗████████╗███████╗ ██████╗██╗  ██╗                     *
 *             ██╔════╝██╔══██╗██║╚══██╔══╝██╔════╝██╔════╝██║  ██║                     *
 *             █████╗  ██████╔╝██║   ██║   █████╗  ██║     ███████║                     *
 *             ██╔══╝  ██╔═══╝ ██║   ██║   ██╔══╝  ██║     ██╔══██║                     *
 *             ███████╗██║     ██║   ██║   ███████╗╚██████╗██║  ██║                     *
 *             ╚══════╝╚═╝     ╚═╝   ╚══════╝ ╚═════╝╚═╝  ╚═╝                     *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ */

#ifndef ACOMPONENT_HPP
    #define ACOMPONENT_HPP

    #include "IComponent.hpp"
    #include "Tristate.hpp"
    #include <unordered_map>

namespace nts {
    class AComponent : public IComponent {
    public:
        virtual ~AComponent() = default;
        void setLink(std::size_t pin, IComponent &other, std::size_t otherPin) override;
        Tristate getLink(std::size_t pin) const;
        void simulate(std::size_t /*tick*/) override {}

    protected:
        std::unordered_map<std::size_t, std::pair<IComponent*, std::size_t>> links;
    };
}

#endif /* !ACOMPONENT_HPP */
