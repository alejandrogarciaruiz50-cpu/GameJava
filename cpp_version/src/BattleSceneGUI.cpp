#include "BattleSceneGUI.hpp"
#include <iostream>

BattleSceneGUI::BattleSceneGUI()
    : window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), WINDOW_TITLE)
    , currentRank("ROOKIE")
    , matchesPlayed(0)
{
    loadResources();
    initializeUI();
}

void BattleSceneGUI::loadResources() {
    if (!font.loadFromFile("resources/fonts/arial.ttf")) {
        std::cerr << "Error loading font\n";
        // Use a fallback font or throw an exception
    }
}

void BattleSceneGUI::initializeUI() {
    // Initialize rank text
    rankText.setFont(font);
    rankText.setString("Rank: " + currentRank);
    rankText.setCharacterSize(24);
    rankText.setFillColor(sf::Color::White);
    rankText.setPosition(10, 10);

    // Initialize matches text
    matchesText.setFont(font);
    matchesText.setString("Matches: " + std::to_string(matchesPlayed));
    matchesText.setCharacterSize(20);
    matchesText.setFillColor(sf::Color::White);
    matchesText.setPosition(10, 40);
}

void BattleSceneGUI::run() {
    sf::Clock clock;
    
    while (window.isOpen()) {
        sf::Time elapsed = clock.restart();
        processEvents();
        update(elapsed.asSeconds());
        render();
    }
}

void BattleSceneGUI::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
        // Add other event handling here
    }
}

void BattleSceneGUI::update(float deltaTime) {
    // Update game state
    for (auto& scene : scenes) {
        scene->update(deltaTime);
    }
}

void BattleSceneGUI::render() {
    window.clear(sf::Color(50, 50, 50)); // Dark gray background
    
    // Render UI elements
    window.draw(rankText);
    window.draw(matchesText);
    
    // Render scenes
    for (auto& scene : scenes) {
        scene->render(window);
    }
    
    window.display();
}