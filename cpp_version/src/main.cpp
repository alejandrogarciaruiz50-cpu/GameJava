#include "BattleSceneGUI.hpp"
#include <iostream>

int main() {
    try {
        BattleSceneGUI game;
        game.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}