/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Tue, Mar, 2025                                                     *
 * Title           - B-OOP-400-BAR-4-1-tekspice-candela.garcia-rueda                    *
 * Description     -                                                                    *
 *     main                                                                             *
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

#include "Circuit.hpp"
#include "AComponent.hpp"
#include <iostream>
#include <memory>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>

#include "AndComponent.hpp"
#include "OrComponent.hpp"
#include "NotComponent.hpp"
#include "TrueComponent.hpp"
#include "FalseComponent.hpp"
#include "InputComponent.hpp"
#include "OutputComponent.hpp"
#include "ClockComponent.hpp"
#include "ComponentFactory.hpp"
#include "IComponent.hpp"
#include "Tristate.hpp"


std::string trim(const std::string &str) {
    size_t first = str.find_first_not_of(" \t");
    if (first == std::string::npos) {
        return "";
    }
    size_t last = str.find_last_not_of(" \t");
    return str.substr(first, (last - first + 1));
}

std::vector<std::string> split(const std::string &str, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(str);
    while (std::getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

void simulateTick(nts::Circuit &circuit, std::size_t tick) {
    circuit.simulate(tick);
}

void displayState(const nts::Circuit &circuit, std::size_t tick) {
    std::cout << "tick: " << tick << std::endl;
    
    std::vector<std::string> inputNames;
    for (const auto &pair : circuit.getComponents()) {
        if (dynamic_cast<nts::InputComponent*>(pair.second.get()) ||
            dynamic_cast<nts::ClockComponent*>(pair.second.get()))
        {
            inputNames.push_back(pair.first);
        }
    }
    std::sort(inputNames.begin(), inputNames.end());
    std::cout << "input(s):" << std::endl;
    for (const auto &name : inputNames)
        std::cout << "  " << name << ": " << circuit.getComponents().at(name)->compute(1) << std::endl;
    
    std::vector<std::string> outputNames;
    for (const auto &pair : circuit.getComponents()) {
        if (dynamic_cast<nts::OutputComponent*>(pair.second.get())) {
            outputNames.push_back(pair.first);
        }
    }
    std::sort(outputNames.begin(), outputNames.end());
    std::cout << "output(s):" << std::endl;
    for (const auto &name : outputNames)
        std::cout << "  " << name << ": " << circuit.getComponents().at(name)->compute(1) << std::endl;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        std::cerr << "Usage: ./nanotekspice <circuit_file>" << std::endl;
        return 84;
    }

    std::ifstream file(argv[1]);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << argv[1] << std::endl;
        return 84;
    }

    nts::Circuit circuit;
    std::string line;
    std::size_t tick = 0;
    bool chipsetsSection = false;
    bool linksSection = false;

    while (std::getline(file, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') {
            continue;
        }
        if (line == ".chipsets:") {
            chipsetsSection = true;
            linksSection = false;
        } else if (line == ".links:") {
            chipsetsSection = false;
            linksSection = true;
        } else if (chipsetsSection) {
            std::vector<std::string> tokens = split(line, ' ');
            if (tokens.size() == 2) {
                std::string type = tokens[0];
                std::string name = tokens[1];
                try {
                    std::unique_ptr<nts::IComponent> component = createComponent(type);
                    circuit.addComponent(name, std::move(component));
                } catch (const std::runtime_error &e) {
                    std::cerr << "Error: " << e.what() << std::endl;
                    return 84;
                }
            } else {
                std::cerr << "Error: Invalid component declaration: " << line << std::endl;
                return 84;
            }
        } else if (linksSection) {
            std::vector<std::string> tokens = split(line, ' ');
            if (tokens.size() != 2) {
                std::cerr << "Error: Invalid link format: " << line << std::endl;
                return 84;
            }
            std::vector<std::string> comp1Tokens = split(tokens[0], ':');
            std::vector<std::string> comp2Tokens = split(tokens[1], ':');
            if (comp1Tokens.size() != 2 || comp2Tokens.size() != 2) {
                std::cerr << "Error: Invalid link format: " << line << std::endl;
                return 84;
            }
            std::string comp1Name = comp1Tokens[0];
            std::size_t comp1Pin = std::stoul(comp1Tokens[1]);
            std::string comp2Name = comp2Tokens[0];
            std::size_t comp2Pin = std::stoul(comp2Tokens[1]);

            nts::IComponent *comp1 = circuit.getComponent(comp1Name);
            nts::IComponent *comp2 = circuit.getComponent(comp2Name);
            if (comp1 && comp2) {
                comp1->setLink(comp1Pin, *comp2, comp2Pin);
                comp2->setLink(comp2Pin, *comp1, comp1Pin);
            } else {
                std::cerr << "Error: Unknown component name in links: " << line << std::endl;
                return 84;
            }
        }
    }

    while (true) {
        std::cout << "> " << std::flush;
        std::string command;
        std::getline(std::cin, command);

        if (command == "exit") {
            break;
        } else if (command == "simulate") {
            simulateTick(circuit, ++tick);
        } else if (command == "display") {
            displayState(circuit, tick);
        } else if (command.find("=") != std::string::npos) {
            std::vector<std::string> tokens = split(command, '=');
            if (tokens.size() == 2) {
                std::string inputName = tokens[0];
                std::string inputValueStr = tokens[1];
                nts::IComponent *inputComponent = circuit.getComponent(inputName);
                if (inputComponent && (dynamic_cast<nts::InputComponent*>(inputComponent) ||
                    dynamic_cast<nts::ClockComponent*>(inputComponent))) {
                    nts::Tristate inputValue;
                    if (inputValueStr == "0") {
                        inputValue = nts::Tristate::FALSE;
                    } else if (inputValueStr == "1") {
                        inputValue = nts::Tristate::TRUE;
                    } else if (inputValueStr == "U") {
                        inputValue = nts::Tristate::UNDEFINED;
                    } else {
                        std::cerr << "Error: Invalid input value: " << inputValueStr << std::endl;
                        continue;
                    }
                    dynamic_cast<nts::InputComponent*>(inputComponent)->setValue(inputValue);
                } else {
                    std::cerr << "Error: Invalid input component name: " << inputName << std::endl;
                }
            } else {
                std::cerr << "Error: Invalid input command format: " << command << std::endl;
            }
        } else {
            std::cout << "Invalid command" << std::endl;
        }
    }
    return 0;
}
