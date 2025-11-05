#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <unordered_map>
#include <functional>
#include <vector>

class Scene {
public:
    virtual ~Scene() = default;

    virtual void load() = 0;
    virtual void unload() = 0;
    
    virtual void init() = 0;
    virtual void cleanup() = 0;
    
    virtual void pause() = 0;
    virtual void resume() = 0;
    
    virtual void handleEvent(const sf::Event& event) = 0;
    virtual void update(float deltaTime) = 0;
    virtual void fixedUpdate(float fixedDeltaTime) = 0;
    virtual void render(sf::RenderTarget& target) = 0;

    bool isInitialized() const { return initialized; }
    bool isPaused() const { return paused; }
    bool isLoaded() const { return loaded; }

protected:
    bool initialized = false;
    bool paused = false;
    bool loaded = false;
};

class SceneTransition {
public:
    virtual ~SceneTransition() = default;

    virtual void onTransitionBegin(Scene* from, Scene* to) = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render(sf::RenderTarget& target) = 0;
    virtual bool isComplete() const = 0;
};

class SceneSystem {
public:
    using SceneFactory = std::function<std::unique_ptr<Scene>()>;
    using TransitionFactory = std::function<std::unique_ptr<SceneTransition>()>;

    static SceneSystem& getInstance() {
        static SceneSystem instance;
        return instance;
    }

    // Scene registration
    template<typename T>
    void registerScene(const std::string& name) {
        sceneFactories[name] = []() { return std::make_unique<T>(); };
    }

    template<typename T>
    void registerTransition(const std::string& name) {
        transitionFactories[name] = []() { return std::make_unique<T>(); };
    }

    // Scene management
    void changeScene(const std::string& sceneName, 
                    const std::string& transitionName = "");
    void pushScene(const std::string& sceneName,
                  const std::string& transitionName = "");
    void popScene(const std::string& transitionName = "");
    
    Scene* getCurrentScene();
    const Scene* getCurrentScene() const;
    
    size_t getSceneCount() const { return sceneStack.size(); }
    bool hasScene() const { return !sceneStack.empty(); }

    // Scene preloading
    void preloadScene(const std::string& sceneName);
    void unloadScene(const std::string& sceneName);
    bool isSceneLoaded(const std::string& sceneName) const;

    // Update and render
    void handleEvent(const sf::Event& event);
    void update(float deltaTime);
    void fixedUpdate(float fixedDeltaTime);
    void render(sf::RenderTarget& target);

private:
    SceneSystem() = default;
    SceneSystem(const SceneSystem&) = delete;
    SceneSystem& operator=(const SceneSystem&) = delete;

    void startTransition(Scene* from, Scene* to, const std::string& transitionName);
    void updateTransition(float deltaTime);
    
    std::vector<std::unique_ptr<Scene>> sceneStack;
    std::unordered_map<std::string, SceneFactory> sceneFactories;
    std::unordered_map<std::string, TransitionFactory> transitionFactories;
    std::unordered_map<std::string, std::unique_ptr<Scene>> preloadedScenes;
    
    std::unique_ptr<SceneTransition> activeTransition;
    std::unique_ptr<Scene> nextScene;
};