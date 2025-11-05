#include "SceneSystem.hpp"

void SceneSystem::changeScene(const std::string& sceneName,
                            const std::string& transitionName) {
    auto it = sceneFactories.find(sceneName);
    if (it == sceneFactories.end()) {
        return;
    }

    // Create new scene
    std::unique_ptr<Scene> newScene;
    
    // Check if scene is preloaded
    auto preloadedIt = preloadedScenes.find(sceneName);
    if (preloadedIt != preloadedScenes.end()) {
        newScene = std::move(preloadedIt->second);
        preloadedScenes.erase(preloadedIt);
    } else {
        newScene = it->second();
        newScene->load();
    }

    // Handle transition
    if (!transitionName.empty() && !sceneStack.empty()) {
        startTransition(sceneStack.back().get(), newScene.get(), transitionName);
        nextScene = std::move(newScene);
    } else {
        // Cleanup current scene if it exists
        if (!sceneStack.empty()) {
            sceneStack.back()->cleanup();
            sceneStack.back()->unload();
            sceneStack.clear();
        }

        // Initialize and add new scene
        newScene->init();
        sceneStack.push_back(std::move(newScene));
    }
}

void SceneSystem::pushScene(const std::string& sceneName,
                          const std::string& transitionName) {
    auto it = sceneFactories.find(sceneName);
    if (it == sceneFactories.end()) {
        return;
    }

    // Pause current scene if it exists
    if (!sceneStack.empty()) {
        sceneStack.back()->pause();
    }

    // Create new scene
    std::unique_ptr<Scene> newScene;
    
    // Check if scene is preloaded
    auto preloadedIt = preloadedScenes.find(sceneName);
    if (preloadedIt != preloadedScenes.end()) {
        newScene = std::move(preloadedIt->second);
        preloadedScenes.erase(preloadedIt);
    } else {
        newScene = it->second();
        newScene->load();
    }

    // Handle transition
    if (!transitionName.empty() && !sceneStack.empty()) {
        startTransition(sceneStack.back().get(), newScene.get(), transitionName);
        nextScene = std::move(newScene);
    } else {
        // Initialize and add new scene
        newScene->init();
        sceneStack.push_back(std::move(newScene));
    }
}

void SceneSystem::popScene(const std::string& transitionName) {
    if (sceneStack.empty()) {
        return;
    }

    if (!transitionName.empty() && sceneStack.size() > 1) {
        auto previousScene = sceneStack[sceneStack.size() - 2].get();
        startTransition(sceneStack.back().get(), previousScene, transitionName);
        nextScene = nullptr; // We're popping, not pushing
    } else {
        // Cleanup and remove current scene
        sceneStack.back()->cleanup();
        sceneStack.back()->unload();
        sceneStack.pop_back();

        // Resume previous scene if it exists
        if (!sceneStack.empty()) {
            sceneStack.back()->resume();
        }
    }
}

Scene* SceneSystem::getCurrentScene() {
    return sceneStack.empty() ? nullptr : sceneStack.back().get();
}

const Scene* SceneSystem::getCurrentScene() const {
    return sceneStack.empty() ? nullptr : sceneStack.back().get();
}

void SceneSystem::preloadScene(const std::string& sceneName) {
    auto it = sceneFactories.find(sceneName);
    if (it != sceneFactories.end() && preloadedScenes.find(sceneName) == preloadedScenes.end()) {
        auto scene = it->second();
        scene->load();
        preloadedScenes[sceneName] = std::move(scene);
    }
}

void SceneSystem::unloadScene(const std::string& sceneName) {
    auto it = preloadedScenes.find(sceneName);
    if (it != preloadedScenes.end()) {
        it->second->unload();
        preloadedScenes.erase(it);
    }
}

bool SceneSystem::isSceneLoaded(const std::string& sceneName) const {
    return preloadedScenes.find(sceneName) != preloadedScenes.end();
}

void SceneSystem::handleEvent(const sf::Event& event) {
    if (!sceneStack.empty()) {
        sceneStack.back()->handleEvent(event);
    }
}

void SceneSystem::update(float deltaTime) {
    if (activeTransition) {
        updateTransition(deltaTime);
    } else if (!sceneStack.empty()) {
        sceneStack.back()->update(deltaTime);
    }
}

void SceneSystem::fixedUpdate(float fixedDeltaTime) {
    if (!sceneStack.empty()) {
        sceneStack.back()->fixedUpdate(fixedDeltaTime);
    }
}

void SceneSystem::render(sf::RenderTarget& target) {
    if (activeTransition) {
        activeTransition->render(target);
    } else if (!sceneStack.empty()) {
        sceneStack.back()->render(target);
    }
}

void SceneSystem::startTransition(Scene* from, Scene* to,
                                const std::string& transitionName) {
    auto it = transitionFactories.find(transitionName);
    if (it != transitionFactories.end()) {
        activeTransition = it->second();
        activeTransition->onTransitionBegin(from, to);
    }
}

void SceneSystem::updateTransition(float deltaTime) {
    if (!activeTransition) return;

    activeTransition->update(deltaTime);
    
    if (activeTransition->isComplete()) {
        // Transition is complete
        if (nextScene) {
            // We're pushing or changing scenes
            if (!sceneStack.empty()) {
                sceneStack.back()->cleanup();
                sceneStack.back()->unload();
                if (nextScene) {
                    sceneStack.back() = std::move(nextScene);
                } else {
                    sceneStack.pop_back();
                }
            } else if (nextScene) {
                sceneStack.push_back(std::move(nextScene));
            }
            
            if (!sceneStack.empty()) {
                sceneStack.back()->init();
            }
        } else {
            // We're popping a scene
            sceneStack.back()->cleanup();
            sceneStack.back()->unload();
            sceneStack.pop_back();
            
            if (!sceneStack.empty()) {
                sceneStack.back()->resume();
            }
        }
        
        activeTransition.reset();
        nextScene.reset();
    }
}