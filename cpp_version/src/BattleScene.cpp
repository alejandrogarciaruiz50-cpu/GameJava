#include "BattleScene.hpp"
#include <stdexcept>

BattleScene::BattleScene(const std::string& id, const std::string& name)
    : sceneId(id), sceneName(name) {}

void BattleScene::addEnvironmentalEffect(const std::string& effect, float value) {
    environmentalEffects[effect] = value;
}

float BattleScene::getEnvironmentalEffect(const std::string& effect) const {
    auto it = environmentalEffects.find(effect);
    if (it == environmentalEffects.end()) {
        throw std::runtime_error("Environmental effect not found: " + effect);
    }
    return it->second;
}

template<typename T>
void BattleScene::addInteractiveElement(const std::string& key, T element) {
    interactiveElements[key] = std::make_shared<T>(std::move(element));
}

template<typename T>
T BattleScene::getInteractiveElement(const std::string& key) const {
    auto it = interactiveElements.find(key);
    if (it == interactiveElements.end()) {
        throw std::runtime_error("Interactive element not found: " + key);
    }
    return *std::static_pointer_cast<T>(it->second);
}