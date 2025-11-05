#include "TransitionManager.hpp"
#include <cmath>

// TransitionManager Implementation
TransitionManager::TransitionManager()
    : transitioning(false)
    , paused(false)
    , progress(0.0f)
    , duration(0.0f)
    , currentTime(0.0f)
    , easingFunction([](float t) { return t; }) // Linear easing by default
{
}

void TransitionManager::startTransition(TransitionType type, float duration,
                                      std::function<void()> onComplete) {
    this->currentType = type;
    this->duration = duration;
    this->completionCallback = onComplete;
    this->currentTime = 0.0f;
    this->progress = 0.0f;
    this->transitioning = true;
    this->paused = false;

    // Create appropriate effect based on type
    switch (type) {
        case TransitionType::FADE:
            currentEffect = std::make_unique<FadeTransition>();
            break;
        case TransitionType::SLIDE:
            currentEffect = std::make_unique<SlideTransition>();
            break;
        case TransitionType::SCALE:
            currentEffect = std::make_unique<ScaleTransition>();
            break;
        case TransitionType::DISSOLVE:
            if (auto it = registeredEffects.find("dissolve"); it != registeredEffects.end()) {
                currentEffect = std::make_unique<DissolveTransition>(*it->second);
            }
            break;
        case TransitionType::CUSTOM:
            if (auto it = defaultEffects.find(type); it != defaultEffects.end()) {
                if (auto effect = registeredEffects.find(it->second); 
                    effect != registeredEffects.end()) {
                    currentEffect = std::make_unique<DissolveTransition>(*effect->second);
                }
            }
            break;
    }
}

void TransitionManager::startCustomTransition(std::unique_ptr<TransitionEffect> effect,
                                            float duration,
                                            std::function<void()> onComplete) {
    this->currentType = TransitionType::CUSTOM;
    this->duration = duration;
    this->completionCallback = onComplete;
    this->currentTime = 0.0f;
    this->progress = 0.0f;
    this->transitioning = true;
    this->paused = false;
    this->currentEffect = std::move(effect);
}

void TransitionManager::update(float deltaTime) {
    if (!transitioning || paused) return;

    currentTime += deltaTime;
    progress = std::min(currentTime / duration, 1.0f);
    
    float easedProgress = calculateEasing(progress);
    if (currentEffect) {
        currentEffect->update(easedProgress);
    }

    if (progress >= 1.0f) {
        completeTransition();
    }
}

void TransitionManager::draw(sf::RenderWindow& window) {
    if (!transitioning || !currentEffect) return;

    if (!sourceTexture.getSize().x) {
        initializeTextures(window);
    }

    // Capture current frame
    sourceTexture.clear();
    window.setActive(false);
    sourceTexture.setActive(true);
    // Draw current scene to sourceTexture
    sourceTexture.display();
    sourceTexture.setActive(false);
    window.setActive(true);

    // Apply transition effect
    currentEffect->apply(sourceTexture, targetTexture);

    // Draw result to window
    sprite.setTexture(targetTexture.getTexture());
    window.draw(sprite);
}

void TransitionManager::cancel() {
    transitioning = false;
    progress = 0.0f;
    currentTime = 0.0f;
    currentEffect.reset();
    completionCallback = nullptr;
}

void TransitionManager::pause() {
    paused = true;
}

void TransitionManager::resume() {
    paused = false;
}

void TransitionManager::registerEffect(const std::string& name,
                                     std::unique_ptr<TransitionEffect> effect) {
    registeredEffects[name] = std::move(effect);
}

void TransitionManager::setDefaultEffect(TransitionType type) {
    if (auto it = registeredEffects.begin(); it != registeredEffects.end()) {
        defaultEffects[type] = it->first;
    }
}

void TransitionManager::setEasing(std::function<float(float)> function) {
    easingFunction = std::move(function);
}

void TransitionManager::setColor(const sf::Color& color) {
    if (auto* fade = dynamic_cast<FadeTransition*>(currentEffect.get())) {
        // Update fade color
    }
}

void TransitionManager::setTexture(const sf::Texture& texture) {
    if (auto* dissolve = dynamic_cast<DissolveTransition*>(currentEffect.get())) {
        // Update dissolve texture
    }
}

void TransitionManager::initializeTextures(sf::RenderWindow& window) {
    auto size = window.getSize();
    sourceTexture.create(size.x, size.y);
    targetTexture.create(size.x, size.y);
    sprite.setPosition(0, 0);
}

float TransitionManager::calculateEasing(float t) const {
    return easingFunction ? easingFunction(t) : t;
}

void TransitionManager::completeTransition() {
    transitioning = false;
    if (completionCallback) {
        completionCallback();
    }
    currentEffect.reset();
}

// FadeTransition Implementation
FadeTransition::FadeTransition(const sf::Color& color) {
    overlay.setFillColor(color);
}

void FadeTransition::update(float progress) {
    sf::Color color = overlay.getFillColor();
    color.a = static_cast<sf::Uint8>(255 * progress);
    overlay.setFillColor(color);
}

void FadeTransition::apply(sf::RenderTexture& source, sf::RenderTexture& target) {
    target.clear();
    target.draw(sf::Sprite(source.getTexture()));
    overlay.setSize(sf::Vector2f(target.getSize()));
    target.draw(overlay);
    target.display();
}

// SlideTransition Implementation
SlideTransition::SlideTransition(Direction dir) : direction(dir) {}

void SlideTransition::update(float progress) {
    float amount = progress;
    switch (direction) {
        case Direction::LEFT:
            offset = sf::Vector2f(-amount * 100.0f, 0);
            break;
        case Direction::RIGHT:
            offset = sf::Vector2f(amount * 100.0f, 0);
            break;
        case Direction::UP:
            offset = sf::Vector2f(0, -amount * 100.0f);
            break;
        case Direction::DOWN:
            offset = sf::Vector2f(0, amount * 100.0f);
            break;
    }
}

void SlideTransition::apply(sf::RenderTexture& source, sf::RenderTexture& target) {
    target.clear();
    sf::Sprite sprite(source.getTexture());
    sprite.setPosition(offset);
    target.draw(sprite);
    target.display();
}

// ScaleTransition Implementation
ScaleTransition::ScaleTransition(bool zoomIn) : zoomIn(zoomIn) {}

void ScaleTransition::update(float progress) {
    scale = zoomIn ? 1.0f + progress : 1.0f - progress * 0.5f;
}

void ScaleTransition::apply(sf::RenderTexture& source, sf::RenderTexture& target) {
    target.clear();
    sf::Sprite sprite(source.getTexture());
    sprite.setScale(scale, scale);
    sprite.setPosition(
        (target.getSize().x - source.getSize().x * scale) / 2.0f,
        (target.getSize().y - source.getSize().y * scale) / 2.0f
    );
    target.draw(sprite);
    target.display();
}

// DissolveTransition Implementation
DissolveTransition::DissolveTransition(const sf::Texture& noiseTexture) {
    if (!shader.loadFromFile("resources/shaders/dissolve.frag", sf::Shader::Fragment)) {
        throw std::runtime_error("Failed to load dissolve shader");
    }
    shader.setUniform("noiseTexture", noiseTexture);
}

void DissolveTransition::update(float progress) {
    threshold = progress;
}

void DissolveTransition::apply(sf::RenderTexture& source, sf::RenderTexture& target) {
    target.clear();
    shader.setUniform("threshold", threshold);
    sf::Sprite sprite(source.getTexture());
    target.draw(sprite, &shader);
    target.display();
}