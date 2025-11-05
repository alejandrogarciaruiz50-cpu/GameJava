#include "CharacterAnimation.hpp"
#include <stdexcept>

CharacterAnimation::CharacterAnimation(const std::string& texturePath) 
    : currentFrame(0)
    , currentTime(0)
    , playing(false)
    , looping(false)
{
    texture = std::make_shared<sf::Texture>();
    if (!texture->loadFromFile(texturePath)) {
        throw std::runtime_error("Failed to load texture: " + texturePath);
    }
    sprite.setTexture(*texture);
}

void CharacterAnimation::addAnimation(const std::string& name, const std::vector<Frame>& frames) {
    if (frames.empty()) {
        throw std::invalid_argument("Animation frames cannot be empty");
    }
    animations[name] = frames;
}

void CharacterAnimation::play(const std::string& name, bool loop) {
    auto it = animations.find(name);
    if (it == animations.end()) {
        throw std::runtime_error("Animation not found: " + name);
    }
    
    currentAnimation = name;
    currentFrame = 0;
    currentTime = 0;
    playing = true;
    looping = loop;
    
    // Set initial frame
    sprite.setTextureRect(animations[currentAnimation][0].textureRect);
}

void CharacterAnimation::stop() {
    playing = false;
    currentFrame = 0;
    currentTime = 0;
}

void CharacterAnimation::pause() {
    playing = false;
}

void CharacterAnimation::resume() {
    playing = true;
}

void CharacterAnimation::update(float deltaTime) {
    if (!playing) return;
    
    auto& frames = animations[currentAnimation];
    currentTime += deltaTime;
    
    // Check if we need to advance to next frame
    while (currentTime >= frames[currentFrame].duration) {
        currentTime -= frames[currentFrame].duration;
        currentFrame++;
        
        // Check if animation is complete
        if (currentFrame >= frames.size()) {
            if (looping) {
                currentFrame = 0;
            } else {
                playing = false;
                currentFrame = frames.size() - 1;
                break;
            }
        }
        
        sprite.setTextureRect(frames[currentFrame].textureRect);
    }
}

void CharacterAnimation::draw(sf::RenderWindow& window, const sf::Vector2f& position) {
    sprite.setPosition(position);
    window.draw(sprite);
}

void CharacterAnimation::setScale(float scaleX, float scaleY) {
    sprite.setScale(scaleX, scaleY);
}

void CharacterAnimation::setColor(const sf::Color& color) {
    sprite.setColor(color);
}