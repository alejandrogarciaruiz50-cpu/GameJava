#pragma once

#include <SFML/System/Vector2.hpp>
#include <memory>
#include <vector>
#include <string>
#include <functional>
#include <unordered_map>

class CombatSystem {
public:
    // Tipos de daño
    enum class DamageType {
        Physical,
        Magic,
        Fire,
        Ice,
        Lightning,
        True    // Daño que ignora defensas
    };

    // Estructura para stats de combate
    struct CombatStats {
        float maxHealth = 100.0f;
        float currentHealth = 100.0f;
        float attack = 10.0f;
        float defense = 5.0f;
        float magicAttack = 10.0f;
        float magicDefense = 5.0f;
        float speed = 100.0f;
        float criticalChance = 0.05f;
        float criticalMultiplier = 1.5f;
        
        std::unordered_map<DamageType, float> resistances;
        std::unordered_map<DamageType, float> vulnerabilities;
    };

    // Estructura para definir un ataque
    struct Attack {
        std::string name;
        DamageType type;
        float baseDamage;
        float range;
        float cooldown;
        float lastUseTime;
        bool isRanged;
        std::function<void(const sf::Vector2f&)> onUse;
    };

    // Estructura para efectos de estado
    struct StatusEffect {
        enum class Type {
            Poison,
            Burn,
            Freeze,
            Stun,
            Buff,
            Debuff
        };

        Type type;
        float duration;
        float tickTime;
        float lastTickTime;
        float value;
        std::function<void(class CombatEntity*)> onTick;
        std::function<void(class CombatEntity*)> onEnd;
    };

    // Clase base para entidades de combate
    class CombatEntity {
    public:
        CombatEntity();
        virtual ~CombatEntity() = default;

        // Stats
        void setStats(const CombatStats& stats);
        const CombatStats& getStats() const { return stats; }
        
        // Posición y movimiento
        void setPosition(const sf::Vector2f& pos);
        const sf::Vector2f& getPosition() const { return position; }
        
        // Salud y daño
        void takeDamage(float amount, DamageType type);
        void heal(float amount);
        bool isAlive() const { return stats.currentHealth > 0; }
        
        // Ataques
        void addAttack(const std::string& name, const Attack& attack);
        void removeAttack(const std::string& name);
        bool useAttack(const std::string& name, const sf::Vector2f& target);
        bool canUseAttack(const std::string& name) const;
        
        // Efectos de estado
        void addStatusEffect(const std::string& name, const StatusEffect& effect);
        void removeStatusEffect(const std::string& name);
        bool hasStatusEffect(const std::string& name) const;
        
        // Eventos
        void setOnDamageTaken(std::function<void(float, DamageType)> callback);
        void setOnDeath(std::function<void()> callback);
        void setOnStatusEffectApplied(std::function<void(const std::string&)> callback);
        
        // Actualización
        virtual void update(float deltaTime);

    protected:
        CombatStats stats;
        sf::Vector2f position;
        
        std::unordered_map<std::string, Attack> attacks;
        std::unordered_map<std::string, StatusEffect> statusEffects;
        
        std::function<void(float, DamageType)> onDamageTaken;
        std::function<void()> onDeath;
        std::function<void(const std::string&)> onStatusEffectApplied;
    };

    static CombatSystem& getInstance() {
        static CombatSystem instance;
        return instance;
    }

    // Gestión de entidades
    void addEntity(std::shared_ptr<CombatEntity> entity);
    void removeEntity(CombatEntity* entity);
    void clearEntities();
    
    // Consultas
    std::vector<CombatEntity*> getEntitiesInRange(const sf::Vector2f& position, float range);
    std::vector<CombatEntity*> getEntitiesInArea(const sf::Vector2f& center, float radius);
    CombatEntity* getClosestEntity(const sf::Vector2f& position, float maxRange = -1);
    
    // Cálculo de daño
    float calculateDamage(const CombatStats& attacker, const CombatStats& defender,
                         float baseDamage, DamageType type);
    
    // Sistema de equipo
    void setTeam(CombatEntity* entity, int team);
    bool areEnemies(CombatEntity* a, CombatEntity* b) const;
    
    // Actualización del sistema
    void update(float deltaTime);

private:
    CombatSystem() = default;
    CombatSystem(const CombatSystem&) = delete;
    CombatSystem& operator=(const CombatSystem&) = delete;

    std::vector<std::shared_ptr<CombatEntity>> entities;
    std::unordered_map<CombatEntity*, int> teams;
};