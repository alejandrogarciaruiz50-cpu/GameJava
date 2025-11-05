#ifndef CHARACTER_ANIMATION_HPP
#define CHARACTER_ANIMATION_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <memory>

class CharacterAnimation {
public:
    struct Frame {
        sf::IntRect textureRect;
        float duration;
    };

    CharacterAnimation(const std::string& texturePath);
    
    void addAnimation(const std::string& name, const std::vector<Frame>& frames);
    void play(const std::string& name, bool loop = true);
    void stop();
    void pause();
    void resume();
    void update(float deltaTime);
    void draw(sf::RenderWindow& window, const sf::Vector2f& position);

    void setScale(float scaleX, float scaleY);
    void setColor(const sf::Color& color);
    bool isPlaying() const { return playing; }
    
private:
    std::shared_ptr<sf::Texture> texture;
    sf::Sprite sprite;
    std::map<std::string, std::vector<Frame>> animations;
    std::string currentAnimation;
    size_t currentFrame;
    float currentTime;
    bool playing;
    bool looping;
};

#endif // CHARACTER_ANIMATION_HPP