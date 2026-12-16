#include <iostream>
#include <sstream>
#include <string>
#include <interaction/GameFacade.hpp>

int main() {
    GameFacade game;

    std::cout << "=== MMO RPG ===\n";
    std::cout << "Lab 5: Save and load.\n";
    std::cout << "Type help for commands or exit to quit. Separate multiple commands with a semicolon (;).\n\n";

    std::string input;
    bool running = true;
    while (running && std::cout << "> " && std::getline(std::cin, input)) {
        std::istringstream line(input);
        std::string command;
        while (running && std::getline(line, command, ';')) {
            const auto first = command.find_first_not_of(" \t\r");
            if (first == std::string::npos) continue;

            const auto last = command.find_last_not_of(" \t\r");
            command = command.substr(first, last - first + 1);
            if (command == "exit") {
                game.processInput(command);
                std::cout << "Game ended.\n";
                running = false;
            } else {
                std::cout << game.processInput(command) << '\n';
            }
        }
    }
    return 0;
}
