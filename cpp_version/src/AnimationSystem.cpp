#include "AnimationSystem.hpp"

// Animation Implementation
AnimationSystem::Animation::Animation(const std::string& name)
    : name(name)
    , currentFrameIndex(0)
    , timeInCurrentFrame(0.0f)
    , isLooping(true)
    , playbackSpeed(1.0f)
{}

void AnimationSystem::Animation::addFrame(const sf::IntRect& rect, float duration) {
    frames.push_back({rect, duration});
}

void AnimationSystem::Animation::update(float deltaTime) {
    if (frames.empty()) return;

    timeInCurrentFrame += deltaTime * playbackSpeed;
    
    while (timeInCurrentFrame >= frames[currentFrameIndex].duration) {
        timeInCurrentFrame -= frames[currentFrameIndex].duration;
        
        if (currentFrameIndex + 1 < frames.size()) {
            ++currentFrameIndex;
        } else if (isLooping) {
            currentFrameIndex = 0;
        }
    }
}

const AnimationSystem::Frame& AnimationSystem::Animation::getCurrentFrame() const {
    return frames[currentFrameIndex];
}

void AnimationSystem::Animation::reset() {
    currentFrameIndex = 0;
    timeInCurrentFrame = 0.0f;
}

// AnimatedSprite Implementation
AnimationSystem::AnimatedSprite::AnimatedSprite()
    : currentAnimation(nullptr)
    , isPaused(false)
{}

AnimationSystem::AnimatedSprite::AnimatedSprite(const sf::Texture& texture)
    : sprite(texture)
    , currentAnimation(nullptr)
    , isPaused(false)
{}

void AnimationSystem::AnimatedSprite::setTexture(const sf::Texture& texture) {
    sprite.setTexture(texture);
}

void AnimationSystem::AnimatedSprite::addAnimation(std::unique_ptr<Animation> animation) {
    animations[animation->getName()] = std::move(animation);
}

void AnimationSystem::AnimatedSprite::playAnimation(const std::string& name, bool reset) {
    auto it = animations.find(name);
    if (it != animations.end()) {
        if (currentAnimation != it->second.get() || reset) {
            currentAnimation = it->second.get();
            currentAnimation->reset();
            isPaused = false;
        }
    }
}

void AnimationSystem::AnimatedSprite::stopAnimation() {
    currentAnimation = nullptr;
    isPaused = false;
}

void AnimationSystem::AnimatedSprite::pauseAnimation() {
    isPaused = true;
}

void AnimationSystem::AnimatedSprite::resumeAnimation() {
    isPaused = false;
}

void AnimationSystem::AnimatedSprite::update(float deltaTime) {
    if (currentAnimation && !isPaused) {
        currentAnimation->update(deltaTime);
        sprite.setTextureRect(currentAnimation->getCurrentFrame().textureRect);
    }
}

void AnimationSystem::AnimatedSprite::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(sprite, states);
}

const std::string& AnimationSystem::AnimatedSprite::getCurrentAnimationName() const {
    static const std::string emptyString;
    return currentAnimation ? currentAnimation->getName() : emptyString;
}

// AnimationSystem Implementation
void AnimationSystem::update(float deltaTime) {
    for (auto& sprite : sprites) {
        sprite->update(deltaTime);
    }
}

AnimationSystem::AnimatedSprite* AnimationSystem::createAnimatedSprite(const sf::Texture& texture) {
    sprites.push_back(std::make_unique<AnimatedSprite>(texture));
    return sprites.back().get();
}

void AnimationSystem::removeAnimatedSprite(AnimatedSprite* sprite) {
    sprites.erase(
        std::remove_if(sprites.begin(), sprites.end(),
            [sprite](const auto& ptr) { return ptr.get() == sprite; }),
        sprites.end()
    );
}