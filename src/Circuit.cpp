/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Tue, Mar, 2025                                                     *
 * Title           - B-OOP-400-BAR-4-1-tekspice-candela.garcia-rueda                    *
 * Description     -                                                                    *
 *     Circuit                                                                          *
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

#include "AComponent.hpp"
#include "Circuit.hpp"
#include <stdexcept>

namespace nts {
    void Circuit::addComponent(const std::string &name, std::unique_ptr<IComponent> component) {
        if (components.find(name) != components.end()) {
            throw std::runtime_error("Component already exists: " + name);
        }
        components.insert({name, std::move(component)});
    }

    IComponent* Circuit::getComponent(const std::string &name) const {
        auto it = components.find(name);
        if (it == components.end()) {
            throw std::runtime_error("Unknown component: " + name);
        }
        return it->second.get();
    }

    void Circuit::simulate(std::size_t tick) {
        for (auto &compPair : components) {
            compPair.second->simulate(tick);
        }
    }

    void Circuit::display() const {}

    const std::unordered_map<std::string, std::unique_ptr<IComponent>>& Circuit::getComponents() const {
        return components;
    }
}
