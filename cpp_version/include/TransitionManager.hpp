#ifndef TRANSITION_MANAGER_HPP
#define TRANSITION_MANAGER_HPP

#include <SFML/Graphics.hpp>
#include <functional>
#include <memory>
#include <string>
#include <map>

class TransitionManager {
public:
    enum class TransitionType {
        FADE,
        SLIDE,
        SCALE,
        DISSOLVE,
        PIXELATE,
        CUSTOM
    };

    struct TransitionEffect {
        virtual ~TransitionEffect() = default;
        virtual void update(float progress) = 0;
        virtual void apply(sf::RenderTexture& source, sf::RenderTexture& target) = 0;
    };

    static TransitionManager& getInstance() {
        static TransitionManager instance;
        return instance;
    }

    // Transition Control
    void startTransition(TransitionType type, float duration,
                        std::function<void()> onComplete = nullptr);
    void startCustomTransition(std::unique_ptr<TransitionEffect> effect, float duration,
                             std::function<void()> onComplete = nullptr);
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);

    // State Management
    bool isTransitioning() const { return transitioning; }
    float getProgress() const { return progress; }
    void cancel();
    void pause();
    void resume();

    // Effect Management
    void registerEffect(const std::string& name, std::unique_ptr<TransitionEffect> effect);
    void setDefaultEffect(TransitionType type);

    // Transition Properties
    void setEasing(std::function<float(float)> easingFunction);
    void setColor(const sf::Color& color);
    void setTexture(const sf::Texture& texture);

private:
    TransitionManager();
    TransitionManager(const TransitionManager&) = delete;
    TransitionManager& operator=(const TransitionManager&) = delete;

    bool transitioning;
    bool paused;
    float progress;
    float duration;
    float currentTime;

    TransitionType currentType;
    std::unique_ptr<TransitionEffect> currentEffect;
    std::function<void()> completionCallback;
    std::function<float(float)> easingFunction;

    sf::RenderTexture sourceTexture;
    sf::RenderTexture targetTexture;
    sf::Sprite sprite;

    std::map<std::string, std::unique_ptr<TransitionEffect>> registeredEffects;
    std::map<TransitionType, std::string> defaultEffects;

    void initializeTextures(sf::RenderWindow& window);
    float calculateEasing(float progress) const;
    void completeTransition();
};

// Predefined Transition Effects
class FadeTransition : public TransitionManager::TransitionEffect {
public:
    explicit FadeTransition(const sf::Color& color = sf::Color::Black);
    void update(float progress) override;
    void apply(sf::RenderTexture& source, sf::RenderTexture& target) override;

private:
    sf::RectangleShape overlay;
};

class SlideTransition : public TransitionManager::TransitionEffect {
public:
    enum class Direction { LEFT, RIGHT, UP, DOWN };
    explicit SlideTransition(Direction dir = Direction::RIGHT);
    void update(float progress) override;
    void apply(sf::RenderTexture& source, sf::RenderTexture& target) override;

private:
    Direction direction;
    sf::Vector2f offset;
};

class ScaleTransition : public TransitionManager::TransitionEffect {
public:
    explicit ScaleTransition(bool zoomIn = true);
    void update(float progress) override;
    void apply(sf::RenderTexture& source, sf::RenderTexture& target) override;

private:
    bool zoomIn;
    float scale;
};

class DissolveTransition : public TransitionManager::TransitionEffect {
public:
    explicit DissolveTransition(const sf::Texture& noiseTexture);
    void update(float progress) override;
    void apply(sf::RenderTexture& source, sf::RenderTexture& target) override;

private:
    sf::Shader shader;
    float threshold;
};

#endif // TRANSITION_MANAGER_HPP