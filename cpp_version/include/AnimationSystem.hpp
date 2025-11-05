#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <unordered_map>
#include <vector>
#include <memory>

class AnimationSystem {
public:
    struct Frame {
        sf::IntRect textureRect;
        float duration;
    };

    class Animation {
    public:
        Animation(const std::string& name);
        
        void addFrame(const sf::IntRect& rect, float duration);
        void setLooping(bool loop) { isLooping = loop; }
        void setPlaybackSpeed(float speed) { playbackSpeed = speed; }
        
        const std::string& getName() const { return name; }
        bool isFinished() const { return !isLooping && currentFrameIndex >= frames.size() - 1; }
        
        void update(float deltaTime);
        const Frame& getCurrentFrame() const;
        void reset();

    private:
        std::string name;
        std::vector<Frame> frames;
        size_t currentFrameIndex;
        float timeInCurrentFrame;
        bool isLooping;
        float playbackSpeed;
    };

    class AnimatedSprite {
    public:
        AnimatedSprite();
        explicit AnimatedSprite(const sf::Texture& texture);

        void setTexture(const sf::Texture& texture);
        void addAnimation(std::unique_ptr<Animation> animation);
        void playAnimation(const std::string& name, bool reset = true);
        void stopAnimation();
        void pauseAnimation();
        void resumeAnimation();

        void update(float deltaTime);
        void draw(sf::RenderTarget& target, sf::RenderStates states = sf::RenderStates::Default) const;

        void setPosition(const sf::Vector2f& position) { sprite.setPosition(position); }
        void setScale(const sf::Vector2f& scale) { sprite.setScale(scale); }
        void setRotation(float angle) { sprite.setRotation(angle); }
        void setColor(const sf::Color& color) { sprite.setColor(color); }

        const sf::Vector2f& getPosition() const { return sprite.getPosition(); }
        const sf::Vector2f& getScale() const { return sprite.getScale(); }
        float getRotation() const { return sprite.getRotation(); }
        const sf::Color& getColor() const { return sprite.getColor(); }

        bool isPlaying() const { return currentAnimation && !isPaused; }
        const std::string& getCurrentAnimationName() const;

    private:
        sf::Sprite sprite;
        std::unordered_map<std::string, std::unique_ptr<Animation>> animations;
        Animation* currentAnimation;
        bool isPaused;
    };

    static AnimationSystem& getInstance() {
        static AnimationSystem instance;
        return instance;
    }

    void update(float deltaTime);
    AnimatedSprite* createAnimatedSprite(const sf::Texture& texture);
    void removeAnimatedSprite(AnimatedSprite* sprite);

private:
    AnimationSystem() = default;
    AnimationSystem(const AnimationSystem&) = delete;
    AnimationSystem& operator=(const AnimationSystem&) = delete;

    std::vector<std::unique_ptr<AnimatedSprite>> sprites;
};