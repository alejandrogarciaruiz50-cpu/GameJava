#pragma once

#include <SFML/System/Vector2.hpp>
#include <string>
#include <memory>
#include <vector>
#include <unordered_map>
#include <functional>

class AbilitySystem {
public:
    // Tipos de habilidades
    enum class AbilityType {
        Active,     // Requiere activación manual
        Passive,    // Siempre activa
        Toggle,     // Se puede activar/desactivar
        Charged,    // Puede cargarse
        Ultimate    // Habilidad especial/ultimate
    };

    // Estado de la habilidad
    enum class AbilityState {
        Ready,
        Active,
        Cooldown,
        Disabled
    };

    // Costes de la habilidad
    struct AbilityCost {
        float energy = 0.0f;
        float health = 0.0f;
        float mana = 0.0f;
        std::unordered_map<std::string, float> resources;
    };

    // Propiedades de la habilidad
    struct AbilityProperties {
        AbilityType type = AbilityType::Active;
        AbilityCost cost;
        float cooldown = 0.0f;
        float duration = 0.0f;
        float castTime = 0.0f;
        float range = 0.0f;
        bool requiresTarget = false;
        bool canMoveWhileCasting = false;
        int maxCharges = 1;
        float chargeRegenTime = 0.0f;
    };

    // Definición de una habilidad
    class Ability {
    public:
        Ability(const std::string& name, const AbilityProperties& props);
        virtual ~Ability() = default;

        // Estado
        virtual bool canUse() const;
        virtual bool activate(const sf::Vector2f& target = sf::Vector2f(0, 0));
        virtual void deactivate();
        virtual void interrupt();
        virtual void update(float deltaTime);

        // Getters
        const std::string& getName() const { return name; }
        AbilityState getState() const { return state; }
        float getCooldownRemaining() const { return cooldownRemaining; }
        float getDurationRemaining() const { return durationRemaining; }
        int getCurrentCharges() const { return currentCharges; }
        float getChargeProgress() const { return chargeProgress; }
        const AbilityProperties& getProperties() const { return properties; }

        // Callbacks
        void setOnActivate(std::function<void(const sf::Vector2f&)> callback);
        void setOnDeactivate(std::function<void()> callback);
        void setOnCooldownComplete(std::function<void()> callback);
        void setOnChargeGained(std::function<void()> callback);
        void setOnStateChange(std::function<void(AbilityState)> callback);

    protected:
        std::string name;
        AbilityProperties properties;
        AbilityState state;
        
        float cooldownRemaining;
        float durationRemaining;
        float castTimeRemaining;
        int currentCharges;
        float chargeProgress;
        
        std::function<void(const sf::Vector2f&)> onActivate;
        std::function<void()> onDeactivate;
        std::function<void()> onCooldownComplete;
        std::function<void()> onChargeGained;
        std::function<void(AbilityState)> onStateChange;

        void setState(AbilityState newState);
    };

    // Sistema de recursos
    class ResourceSystem {
    public:
        void addResource(const std::string& name, float maxValue);
        void removeResource(const std::string& name);
        void setValue(const std::string& name, float value);
        float getValue(const std::string& name) const;
        float getMaxValue(const std::string& name) const;
        bool hasEnoughResources(const AbilityCost& cost) const;
        void consumeResources(const AbilityCost& cost);
        void regenResources(float deltaTime);

    private:
        struct Resource {
            float current;
            float max;
            float regenRate;
        };
        std::unordered_map<std::string, Resource> resources;
    };

    static AbilitySystem& getInstance() {
        static AbilitySystem instance;
        return instance;
    }

    // Gestión de habilidades
    template<typename T, typename... Args>
    T* createAbility(const std::string& name, const AbilityProperties& props, Args&&... args) {
        auto ability = std::make_unique<T>(name, props, std::forward<Args>(args)...);
        auto ptr = ability.get();
        abilities[name] = std::move(ability);
        return ptr;
    }

    void removeAbility(const std::string& name);
    Ability* getAbility(const std::string& name);
    const Ability* getAbility(const std::string& name) const;
    
    // Gestión de recursos
    ResourceSystem& getResourceSystem() { return resourceSystem; }
    
    // Actualización del sistema
    void update(float deltaTime);

private:
    AbilitySystem() = default;
    AbilitySystem(const AbilitySystem&) = delete;
    AbilitySystem& operator=(const AbilitySystem&) = delete;

    std::unordered_map<std::string, std::unique_ptr<Ability>> abilities;
    ResourceSystem resourceSystem;
};