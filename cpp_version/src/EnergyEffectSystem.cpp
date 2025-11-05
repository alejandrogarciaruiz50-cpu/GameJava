#include "EnergyEffectSystem.hpp"
#include <cmath>

EnergyEffectSystem::EnergyEffectSystem() {}

void EnergyEffectSystem::createEffect(EffectType type, const sf::Vector2f& position, float power) {
    Effect effect;
    effect.type = type;
    effect.particles = std::make_unique<ParticleSystem>();
    effect.timeRemaining = getEffectDuration(type);
    effect.power = std::clamp(power, 0.0f, 1.0f);
    effect.position = position;

    switch (type) {
        case EffectType::CHARGE:
            setupChargeEffect(effect);
            break;
        case EffectType::BURST:
            setupBurstEffect(effect);
            break;
        case EffectType::BEAM:
            setupBeamEffect(effect);
            break;
        case EffectType::WAVE:
            setupWaveEffect(effect);
            break;
    }

    activeEffects.push_back(std::move(effect));
}

void EnergyEffectSystem::update(float deltaTime) {
    // Update active effects
    for (auto& effect : activeEffects) {
        effect.timeRemaining -= deltaTime;
        effect.particles->update(deltaTime);
    }

    // Remove finished effects
    activeEffects.erase(
        std::remove_if(activeEffects.begin(), activeEffects.end(),
            [](const Effect& e) { return e.timeRemaining <= 0; }),
        activeEffects.end()
    );
}

void EnergyEffectSystem::draw(sf::RenderWindow& window) {
    for (const auto& effect : activeEffects) {
        window.draw(*effect.particles);
    }
}

void EnergyEffectSystem::setupChargeEffect(Effect& effect) {
    auto& particles = effect.particles;
    particles->setEmitter(effect.position);
    particles->setParticleLifetime(0.5f);
    particles->setParticleSpeed(50.0f * effect.power, 150.0f * effect.power);
    particles->setParticleSize(2.0f, 4.0f);
    
    auto baseColor = getEnergyColor(effect.type, effect.power);
    particles->setParticleColorOverLifetime([baseColor](float life) {
        return sf::Color(baseColor.r, baseColor.g, baseColor.b, 
                        static_cast<sf::Uint8>(255 * life));
    });
    
    particles->emit(100);
}

void EnergyEffectSystem::setupBurstEffect(Effect& effect) {
    auto& particles = effect.particles;
    particles->setEmitter(effect.position);
    particles->setParticleLifetime(0.3f);
    particles->setParticleSpeed(200.0f * effect.power, 400.0f * effect.power);
    particles->setParticleSize(3.0f, 6.0f);
    
    auto baseColor = getEnergyColor(effect.type, effect.power);
    particles->setParticleColorOverLifetime([baseColor](float life) {
        return sf::Color(baseColor.r, baseColor.g, baseColor.b, 
                        static_cast<sf::Uint8>(255 * life));
    });
    
    particles->emit(50);
}

void EnergyEffectSystem::setupBeamEffect(Effect& effect) {
    auto& particles = effect.particles;
    particles->setEmitter(effect.position);
    particles->setParticleLifetime(0.2f);
    particles->setParticleSpeed(300.0f * effect.power, 500.0f * effect.power);
    particles->setParticleSize(2.0f, 3.0f);
    
    auto baseColor = getEnergyColor(effect.type, effect.power);
    particles->setParticleColorOverLifetime([baseColor](float life) {
        return sf::Color(baseColor.r, baseColor.g, baseColor.b, 
                        static_cast<sf::Uint8>(255 * std::pow(life, 0.5f)));
    });
    
    particles->emit(200);
}

void EnergyEffectSystem::setupWaveEffect(Effect& effect) {
    auto& particles = effect.particles;
    particles->setEmitter(effect.position);
    particles->setParticleLifetime(1.0f);
    particles->setParticleSpeed(100.0f * effect.power, 200.0f * effect.power);
    particles->setParticleSize(4.0f, 8.0f);
    
    auto baseColor = getEnergyColor(effect.type, effect.power);
    particles->setParticleColorOverLifetime([baseColor](float life) {
        return sf::Color(baseColor.r, baseColor.g, baseColor.b, 
                        static_cast<sf::Uint8>(255 * std::sin(life * M_PI)));
    });
    
    particles->emit(150);
}

sf::Color EnergyEffectSystem::getEnergyColor(EffectType type, float power) const {
    switch (type) {
        case EffectType::CHARGE:
            return sf::Color(255, 255, 0); // Yellow
        case EffectType::BURST:
            return sf::Color(255, 128, 0); // Orange
        case EffectType::BEAM:
            return sf::Color(0, 255, 255); // Cyan
        case EffectType::WAVE:
            return sf::Color(255, 0, 255); // Magenta
        default:
            return sf::Color::White;
    }
}

float EnergyEffectSystem::getEffectDuration(EffectType type) const {
    switch (type) {
        case EffectType::CHARGE:
            return 1.0f;
        case EffectType::BURST:
            return 0.5f;
        case EffectType::BEAM:
            return 0.3f;
        case EffectType::WAVE:
            return 2.0f;
        default:
            return 1.0f;
    }
}