#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <stack>
#include <string>
#include <unordered_map>
#include <functional>

class GameState {
public:
    virtual ~GameState() = default;
    
    virtual void init() = 0;
    virtual void cleanup() = 0;

    virtual void pause() = 0;
    virtual void resume() = 0;

    virtual void handleEvent(const sf::Event& event) = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render(sf::RenderWindow& window) = 0;

    bool isInitialized() const { return initialized; }
    bool isPaused() const { return paused; }

protected:
    bool initialized = false;
    bool paused = false;
};

class GameStateSystem {
public:
    static GameStateSystem& getInstance() {
        static GameStateSystem instance;
        return instance;
    }

    // State registration
    template<typename T>
    void registerState(const std::string& name) {
        stateFactories[name] = []() { return std::make_unique<T>(); };
    }

    // State management
    void pushState(const std::string& stateName);
    void popState();
    void changeState(const std::string& stateName);
    void clearStates();

    // State access
    GameState* getCurrentState();
    const GameState* getCurrentState() const;
    bool hasState() const { return !states.empty(); }
    size_t getStateCount() const { return states.size(); }

    // State updates
    void handleEvent(const sf::Event& event);
    void update(float deltaTime);
    void render(sf::RenderWindow& window);

private:
    GameStateSystem() = default;
    GameStateSystem(const GameStateSystem&) = delete;
    GameStateSystem& operator=(const GameStateSystem&) = delete;

    std::stack<std::unique_ptr<GameState>> states;
    std::unordered_map<std::string, std::function<std::unique_ptr<GameState>()>> stateFactories;
};