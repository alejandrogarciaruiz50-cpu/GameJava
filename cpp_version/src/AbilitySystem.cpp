#include "AbilitySystem.hpp"

// Ability Implementation
AbilitySystem::Ability::Ability(const std::string& abilityName, const AbilityProperties& props)
    : name(abilityName)
    , properties(props)
    , state(AbilityState::Ready)
    , cooldownRemaining(0.0f)
    , durationRemaining(0.0f)
    , castTimeRemaining(0.0f)
    , currentCharges(props.maxCharges)
    , chargeProgress(0.0f)
{}

bool AbilitySystem::Ability::canUse() const {
    if (state == AbilityState::Disabled || state == AbilityState::Cooldown) {
        return false;
    }

    if (properties.type == AbilityType::Active || properties.type == AbilityType::Toggle) {
        if (currentCharges <= 0) {
            return false;
        }
    }

    // Verificar recursos
    auto& resourceSystem = AbilitySystem::getInstance().getResourceSystem();
    return resourceSystem.hasEnoughResources(properties.cost);
}

bool AbilitySystem::Ability::activate(const sf::Vector2f& target) {
    if (!canUse()) {
        return false;
    }

    // Consumir recursos
    auto& resourceSystem = AbilitySystem::getInstance().getResourceSystem();
    resourceSystem.consumeResources(properties.cost);

    // Iniciar cast time si es necesario
    if (properties.castTime > 0.0f) {
        castTimeRemaining = properties.castTime;
        setState(AbilityState::Active);
        return true;
    }

    // Activar la habilidad
    if (properties.type != AbilityType::Passive) {
        currentCharges--;
    }

    setState(AbilityState::Active);
    durationRemaining = properties.duration;

    if (onActivate) {
        onActivate(target);
    }

    return true;
}

void AbilitySystem::Ability::deactivate() {
    if (state != AbilityState::Active) {
        return;
    }

    // Iniciar cooldown
    cooldownRemaining = properties.cooldown;
    setState(AbilityState::Cooldown);

    if (onDeactivate) {
        onDeactivate();
    }
}

void AbilitySystem::Ability::interrupt() {
    if (state != AbilityState::Active) {
        return;
    }

    // No consumir carga si se interrumpe durante el cast time
    if (castTimeRemaining > 0.0f) {
        currentCharges++;
    }

    cooldownRemaining = properties.cooldown * 0.5f; // Medio cooldown por interrupción
    setState(AbilityState::Cooldown);
}

void AbilitySystem::Ability::update(float deltaTime) {
    // Actualizar cast time
    if (castTimeRemaining > 0.0f) {
        castTimeRemaining -= deltaTime;
        if (castTimeRemaining <= 0.0f) {
            castTimeRemaining = 0.0f;
            activate(sf::Vector2f(0, 0)); // Activar después del cast
        }
    }

    // Actualizar duración
    if (state == AbilityState::Active && properties.duration > 0.0f) {
        durationRemaining -= deltaTime;
        if (durationRemaining <= 0.0f) {
            deactivate();
        }
    }

    // Actualizar cooldown
    if (state == AbilityState::Cooldown) {
        cooldownRemaining -= deltaTime;
        if (cooldownRemaining <= 0.0f) {
            cooldownRemaining = 0.0f;
            setState(AbilityState::Ready);
            if (onCooldownComplete) {
                onCooldownComplete();
            }
        }
    }

    // Actualizar regeneración de cargas
    if (currentCharges < properties.maxCharges) {
        chargeProgress += deltaTime;
        if (chargeProgress >= properties.chargeRegenTime) {
            chargeProgress -= properties.chargeRegenTime;
            currentCharges++;
            if (onChargeGained) {
                onChargeGained();
            }
        }
    }
}

void AbilitySystem::Ability::setOnActivate(std::function<void(const sf::Vector2f&)> callback) {
    onActivate = callback;
}

void AbilitySystem::Ability::setOnDeactivate(std::function<void()> callback) {
    onDeactivate = callback;
}

void AbilitySystem::Ability::setOnCooldownComplete(std::function<void()> callback) {
    onCooldownComplete = callback;
}

void AbilitySystem::Ability::setOnChargeGained(std::function<void()> callback) {
    onChargeGained = callback;
}

void AbilitySystem::Ability::setOnStateChange(std::function<void(AbilityState)> callback) {
    onStateChange = callback;
}

void AbilitySystem::Ability::setState(AbilityState newState) {
    state = newState;
    if (onStateChange) {
        onStateChange(newState);
    }
}

// ResourceSystem Implementation
void AbilitySystem::ResourceSystem::addResource(const std::string& name, float maxValue) {
    Resource resource{maxValue, maxValue, 0.0f};
    resources[name] = resource;
}

void AbilitySystem::ResourceSystem::removeResource(const std::string& name) {
    resources.erase(name);
}

void AbilitySystem::ResourceSystem::setValue(const std::string& name, float value) {
    auto it = resources.find(name);
    if (it != resources.end()) {
        it->second.current = std::max(0.0f, std::min(value, it->second.max));
    }
}

float AbilitySystem::ResourceSystem::getValue(const std::string& name) const {
    auto it = resources.find(name);
    return it != resources.end() ? it->second.current : 0.0f;
}

float AbilitySystem::ResourceSystem::getMaxValue(const std::string& name) const {
    auto it = resources.find(name);
    return it != resources.end() ? it->second.max : 0.0f;
}

bool AbilitySystem::ResourceSystem::hasEnoughResources(const AbilityCost& cost) const {
    // Verificar recursos básicos
    if (getValue("energy") < cost.energy) return false;
    if (getValue("health") < cost.health) return false;
    if (getValue("mana") < cost.mana) return false;

    // Verificar recursos adicionales
    for (const auto& [name, amount] : cost.resources) {
        if (getValue(name) < amount) return false;
    }

    return true;
}

void AbilitySystem::ResourceSystem::consumeResources(const AbilityCost& cost) {
    // Consumir recursos básicos
    setValue("energy", getValue("energy") - cost.energy);
    setValue("health", getValue("health") - cost.health);
    setValue("mana", getValue("mana") - cost.mana);

    // Consumir recursos adicionales
    for (const auto& [name, amount] : cost.resources) {
        setValue(name, getValue(name) - amount);
    }
}

void AbilitySystem::ResourceSystem::regenResources(float deltaTime) {
    for (auto& [name, resource] : resources) {
        if (resource.current < resource.max) {
            resource.current = std::min(
                resource.current + resource.regenRate * deltaTime,
                resource.max
            );
        }
    }
}

// AbilitySystem Implementation
void AbilitySystem::removeAbility(const std::string& name) {
    abilities.erase(name);
}

AbilitySystem::Ability* AbilitySystem::getAbility(const std::string& name) {
    auto it = abilities.find(name);
    return it != abilities.end() ? it->second.get() : nullptr;
}

const AbilitySystem::Ability* AbilitySystem::getAbility(const std::string& name) const {
    auto it = abilities.find(name);
    return it != abilities.end() ? it->second.get() : nullptr;
}

void AbilitySystem::update(float deltaTime) {
    // Actualizar recursos
    resourceSystem.regenResources(deltaTime);

    // Actualizar habilidades
    for (auto& [name, ability] : abilities) {
        ability->update(deltaTime);
    }
}