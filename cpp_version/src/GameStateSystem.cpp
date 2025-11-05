#include "GameStateSystem.hpp"
#include <stdexcept>

void GameStateSystem::pushState(const std::string& stateName) {
    auto it = stateFactories.find(stateName);
    if (it == stateFactories.end()) {
        throw std::runtime_error("State " + stateName + " not registered");
    }

    // Pause current state if it exists
    if (!states.empty()) {
        states.top()->pause();
    }

    // Create and initialize new state
    auto newState = it->second();
    newState->init();
    states.push(std::move(newState));
}

void GameStateSystem::popState() {
    if (states.empty()) {
        return;
    }

    // Cleanup current state
    states.top()->cleanup();
    states.pop();

    // Resume previous state if it exists
    if (!states.empty()) {
        states.top()->resume();
    }
}

void GameStateSystem::changeState(const std::string& stateName) {
    auto it = stateFactories.find(stateName);
    if (it == stateFactories.end()) {
        throw std::runtime_error("State " + stateName + " not registered");
    }

    // Cleanup current state if it exists
    if (!states.empty()) {
        states.top()->cleanup();
        states.pop();
    }

    // Create and initialize new state
    auto newState = it->second();
    newState->init();
    states.push(std::move(newState));
}

void GameStateSystem::clearStates() {
    while (!states.empty()) {
        states.top()->cleanup();
        states.pop();
    }
}

GameState* GameStateSystem::getCurrentState() {
    return states.empty() ? nullptr : states.top().get();
}

const GameState* GameStateSystem::getCurrentState() const {
    return states.empty() ? nullptr : states.top().get();
}

void GameStateSystem::handleEvent(const sf::Event& event) {
    if (!states.empty()) {
        states.top()->handleEvent(event);
    }
}

void GameStateSystem::update(float deltaTime) {
    if (!states.empty()) {
        states.top()->update(deltaTime);
    }
}

void GameStateSystem::render(sf::RenderWindow& window) {
    if (!states.empty()) {
        states.top()->render(window);
    }
}