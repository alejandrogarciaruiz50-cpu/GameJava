#include "ParticleSystem.hpp"
#include <random>
#include <cmath>

ParticleSystem::ParticleSystem(size_t maxParticles)
    : vertices(sf::Quads)
    , particleLifetime(1.0f)
    , minSpeed(100.0f)
    , maxSpeed(200.0f)
    , minSize(2.0f)
    , maxSize(4.0f)
    , particleColor(sf::Color::White)
{
    particles.reserve(maxParticles);
    vertices.resize(maxParticles * 4);
}

void ParticleSystem::setEmitter(const sf::Vector2f& position) {
    emitterPosition = position;
}

void ParticleSystem::setParticleLifetime(float lifetime) {
    particleLifetime = lifetime;
}

void ParticleSystem::setParticleSpeed(float min, float max) {
    minSpeed = min;
    maxSpeed = max;
}

void ParticleSystem::setParticleSize(float min, float max) {
    minSize = min;
    maxSize = max;
}

void ParticleSystem::setParticleColor(const sf::Color& color) {
    particleColor = color;
}

void ParticleSystem::setParticleColorOverLifetime(std::function<sf::Color(float)> colorFunc) {
    colorOverLifetime = colorFunc;
}

void ParticleSystem::emit(size_t count) {
    for (size_t i = 0; i < count && particles.size() < vertices.getVertexCount() / 4; ++i) {
        Particle particle;
        resetParticle(particle);
        particles.push_back(particle);
    }
}

void ParticleSystem::resetParticle(Particle& particle) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<float> angleDist(0, 2 * M_PI);
    static std::uniform_real_distribution<float> speedDist(minSpeed, maxSpeed);
    static std::uniform_real_distribution<float> sizeDist(minSize, maxSize);

    float angle = angleDist(gen);
    float speed = speedDist(gen);
    
    particle.position = emitterPosition;
    particle.velocity = sf::Vector2f(std::cos(angle) * speed, std::sin(angle) * speed);
    particle.color = particleColor;
    particle.lifetime = particleLifetime;
    particle.maxLifetime = particleLifetime;
    particle.size = sizeDist(gen);
}

void ParticleSystem::update(float deltaTime) {
    // Remove dead particles
    particles.erase(
        std::remove_if(particles.begin(), particles.end(),
            [](const Particle& p) { return p.lifetime <= 0; }),
        particles.end()
    );

    // Update remaining particles
    for (auto& particle : particles) {
        particle.lifetime -= deltaTime;
        particle.position += particle.velocity * deltaTime;
        
        if (colorOverLifetime) {
            particle.color = colorOverLifetime(particle.lifetime / particle.maxLifetime);
        }
    }

    // Update vertex array
    vertices.resize(particles.size() * 4);
    for (size_t i = 0; i < particles.size(); ++i) {
        const auto& particle = particles[i];
        const float size = particle.size;
        const auto& pos = particle.position;
        const auto& color = particle.color;

        sf::Vertex* quad = &vertices[i * 4];

        quad[0].position = pos + sf::Vector2f(-size, -size);
        quad[1].position = pos + sf::Vector2f(size, -size);
        quad[2].position = pos + sf::Vector2f(size, size);
        quad[3].position = pos + sf::Vector2f(-size, size);

        quad[0].color = color;
        quad[1].color = color;
        quad[2].color = color;
        quad[3].color = color;
    }
}

void ParticleSystem::clear() {
    particles.clear();
    vertices.clear();
}

void ParticleSystem::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(vertices, states);
}