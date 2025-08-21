/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Tue, Mar, 2025                                                     *
 * Title           - B-OOP-400-BAR-4-1-tekspice-candela.garcia-rueda                    *
 * Description     -                                                                    *
 *     ComponentFactory                                                                 *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ *
 *                                                                                      *
 *       ▄▀▀█▄▄▄▄  ▄▀▀▄▀▀▀▄  ▄▀▀█▀▄    ▄▀▀▀█▀▀▄  ▄▀▀█▄▄▄▄  ▄▀▄▄▄▄   ▄▀▀▄ ▄▄             *
 *      ▐  ▄▀   ▐ █   █   █ █   █  █  █    █  ▐ ▐  ▄▀   ▐ █ █    ▌ █  █   ▄▀            *
 *        █▄▄▄▄▄  ▐  █▀▀▀▀  ▐   █  ▐  ▐   █       █▄▄▄▄▄  ▐ █      ▐  █▄▄▄█             *
 *        █    ▌     █          █        █        █    ▌    █         █   █             *
 *       ▄▀▄▄▄▄    ▄▀        ▄▀▀▀▀▀▄   ▄▀        ▄▀▄▄▄▄    ▄▀▄▄▄▄▀   ▄▀  ▄▀             *
 *       █    ▐   █         █       █ █          █    ▐   █     ▐   █   █               *
 *       ▐        ▐         ▐       ▐ ▐          ▐        ▐         ▐   ▐               *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ */

#include "ComponentFactory.hpp"
#include "AndComponent.hpp"
#include "OrComponent.hpp"
#include "NotComponent.hpp"
#include "InputComponent.hpp"
#include "ClockComponent.hpp"
#include "TrueComponent.hpp"
#include "FalseComponent.hpp"
#include "OutputComponent.hpp"

std::unique_ptr<nts::IComponent> createComponent(const std::string &type) {
    if (type == "and") {
        return std::make_unique<nts::AndComponent>();
    } else if (type == "or" || type == "4071") {
        return std::make_unique<nts::OrComponent>();
    } else if (type == "not" || type == "4069") {
        return std::make_unique<nts::NotComponent>();
    } else if (type == "input") {
        return std::make_unique<nts::InputComponent>();
    } else if (type == "clock") {
        return std::make_unique<nts::ClockComponent>();
    } else if (type == "true") {
        return std::make_unique<nts::TrueComponent>();
    } else if (type == "false") {
        return std::make_unique<nts::FalseComponent>();
    } else if (type == "output") {
        return std::make_unique<nts::OutputComponent>();
    } else {
        throw std::runtime_error("Unknown component type: " + type);
    }
}
