#ifndef BATTLE_SCENE_HPP
#define BATTLE_SCENE_HPP

#include <string>
#include <map>
#include <memory>
#include <SFML/Graphics.hpp>

class BattleScene {
public:
    BattleScene(const std::string& id, const std::string& name);
    virtual ~BattleScene() = default;

    // Getters
    const std::string& getSceneId() const { return sceneId; }
    const std::string& getSceneName() const { return sceneName; }
    const std::string& getThemeType() const { return themeType; }
    
    // Setters
    void setThemeType(const std::string& type) { themeType = type; }
    
    // Environment effects
    void addEnvironmentalEffect(const std::string& effect, float value);
    float getEnvironmentalEffect(const std::string& effect) const;
    
    // Interactive elements
    template<typename T>
    void addInteractiveElement(const std::string& key, T element);
    
    template<typename T>
    T getInteractiveElement(const std::string& key) const;

    // Render
    virtual void render(sf::RenderWindow& window) = 0;
    virtual void update(float deltaTime) = 0;

private:
    const std::string sceneId;
    const std::string sceneName;
    std::string themeType;
    std::map<std::string, float> environmentalEffects;
    std::map<std::string, std::shared_ptr<void>> interactiveElements;
};

#endif // BATTLE_SCENE_HPP