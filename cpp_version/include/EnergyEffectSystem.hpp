#ifndef ENERGY_EFFECT_SYSTEM_HPP
#define ENERGY_EFFECT_SYSTEM_HPP

#include <SFML/Graphics.hpp>
#include <memory>
#include "ParticleSystem.hpp"

class EnergyEffectSystem {
public:
    enum class EffectType {
        CHARGE,
        BURST,
        BEAM,
        WAVE
    };

    EnergyEffectSystem();
    
    void createEffect(EffectType type, const sf::Vector2f& position, float power = 1.0f);
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);

private:
    struct Effect {
        EffectType type;
        std::unique_ptr<ParticleSystem> particles;
        float timeRemaining;
        float power;
        sf::Vector2f position;
    };

    std::vector<Effect> activeEffects;
    
    void setupChargeEffect(Effect& effect);
    void setupBurstEffect(Effect& effect);
    void setupBeamEffect(Effect& effect);
    void setupWaveEffect(Effect& effect);
    
    sf::Color getEnergyColor(EffectType type, float power) const;
    float getEffectDuration(EffectType type) const;
};

#endif // ENERGY_EFFECT_SYSTEM_HPP