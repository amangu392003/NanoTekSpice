/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Tue, Mar, 2025                                                     *
 * Title           - B-OOP-400-BAR-4-1-tekspice-candela.garcia-rueda                    *
 * Description     -                                                                    *
 *     Circuit                                                                          *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ *
 *                                                                                      *
 *       _|_|_|_|  _|_|_|    _|_|_|  _|_|_|_|_|  _|_|_|_|    _|_|_|  _|    _|           *
 *       _|        _|    _|    _|        _|      _|        _|        _|    _|           *
 *       _|_|_|    _|_|_|      _|        _|      _|_|_|    _|        _|_|_|_|           *
 *       _|        _|          _|        _|      _|        _|        _|    _|           *
 *       _|_|_|_|  _|        _|_|_|      _|      _|_|_|_|    _|_|_|  _|    _|           *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ */

#ifndef CIRCUIT_HPP
    #define CIRCUIT_HPP

    #include "IComponent.hpp"
    #include <string>
    #include <memory>
    #include <unordered_map>

namespace nts {
    class Circuit {
    public:
        void addComponent(const std::string &name, std::unique_ptr<IComponent> component);
        IComponent* getComponent(const std::string &name) const;
        void simulate(std::size_t tick);
        void display() const;
        const std::unordered_map<std::string, std::unique_ptr<nts::IComponent>>& getComponents() const;

    private:
        std::unordered_map<std::string, std::unique_ptr<IComponent>> components;
    };
}

#endif /* !CIRCUIT_HPP */
