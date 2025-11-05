#ifndef BATTLE_SCENE_GUI_HPP
#define BATTLE_SCENE_GUI_HPP

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include "BattleScene.hpp"

class BattleSceneGUI {
public:
    BattleSceneGUI();
    void run();

private:
    void processEvents();
    void update(float deltaTime);
    void render();
    void createMainLayout();
    void createTopPanel();
    void createCenterPanel();
    void createBottomPanel();
    
    // Window
    sf::RenderWindow window;
    
    // UI Elements
    sf::Font font;
    sf::Text rankText;
    sf::Text matchesText;
    
    // Game state
    std::string currentRank;
    int matchesPlayed;
    std::vector<std::unique_ptr<BattleScene>> scenes;
    
    // Resources
    void loadResources();
    void initializeUI();
    
    // Constants
    const unsigned int WINDOW_WIDTH = 800;
    const unsigned int WINDOW_HEIGHT = 600;
    const std::string WINDOW_TITLE = "Battle Scene Game";
};

#endif // BATTLE_SCENE_GUI_HPP