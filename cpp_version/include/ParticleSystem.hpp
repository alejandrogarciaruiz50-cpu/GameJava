#ifndef PARTICLE_SYSTEM_HPP
#define PARTICLE_SYSTEM_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <functional>

class ParticleSystem : public sf::Drawable {
public:
    struct Particle {
        sf::Vector2f position;
        sf::Vector2f velocity;
        sf::Color color;
        float lifetime;
        float maxLifetime;
        float size;
    };

    ParticleSystem(size_t maxParticles = 1000);
    
    void setEmitter(const sf::Vector2f& position);
    void setParticleLifetime(float lifetime);
    void setParticleSpeed(float minSpeed, float maxSpeed);
    void setParticleSize(float minSize, float maxSize);
    void setParticleColor(const sf::Color& color);
    void setParticleColorOverLifetime(std::function<sf::Color(float)> colorFunc);
    
    void emit(size_t count);
    void update(float deltaTime);
    void clear();

private:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    
    std::vector<Particle> particles;
    sf::VertexArray vertices;
    sf::Vector2f emitterPosition;
    
    float particleLifetime;
    float minSpeed;
    float maxSpeed;
    float minSize;
    float maxSize;
    sf::Color particleColor;
    std::function<sf::Color(float)> colorOverLifetime;
    
    void resetParticle(Particle& particle);
};

#endif // PARTICLE_SYSTEM_HPP