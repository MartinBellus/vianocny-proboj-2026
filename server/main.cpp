#include "init.h"
#include "protocol.h"
#include <iostream>
#include <utility>

int main() {
    auto game = init();

    if (!game.has_value()) {
        std::cerr << "Error: " << game.error() << std::endl;
        return 1;
    }

    Game g = std::move(game.value());
    g.run();
    runner::sendCommand("END");
    while (std::cin.get() != std::char_traits<char>::eof()) {}
}
