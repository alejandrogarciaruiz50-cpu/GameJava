#include "CombatSystem.hpp"
#include <algorithm>
#include <cmath>

// CombatEntity Implementation
CombatSystem::CombatEntity::CombatEntity() 
    : position(0, 0)
{
    // Initialize default resistances and vulnerabilities
    for (int i = 0; i <= static_cast<int>(DamageType::True); ++i) {
        stats.resistances[static_cast<DamageType>(i)] = 0.0f;
        stats.vulnerabilities[static_cast<DamageType>(i)] = 0.0f;
    }
}

void CombatSystem::CombatEntity::setStats(const CombatStats& newStats) {
    float healthPercentage = stats.maxHealth > 0 ? 
        stats.currentHealth / stats.maxHealth : 1.0f;
    stats = newStats;
    stats.currentHealth = stats.maxHealth * healthPercentage;
}

void CombatSystem::CombatEntity::setPosition(const sf::Vector2f& pos) {
    position = pos;
}

void CombatSystem::CombatEntity::takeDamage(float amount, DamageType type) {
    if (!isAlive()) return;

    // Apply resistance and vulnerability modifiers
    float resistance = stats.resistances[type];
    float vulnerability = stats.vulnerabilities[type];
    float multiplier = 1.0f - resistance + vulnerability;
    
    float finalDamage = amount * multiplier;
    if (finalDamage < 0) finalDamage = 0;

    stats.currentHealth -= finalDamage;
    if (stats.currentHealth < 0) stats.currentHealth = 0;

    if (onDamageTaken) {
        onDamageTaken(finalDamage, type);
    }

    if (stats.currentHealth <= 0 && onDeath) {
        onDeath();
    }
}

void CombatSystem::CombatEntity::heal(float amount) {
    if (!isAlive()) return;

    stats.currentHealth += amount;
    if (stats.currentHealth > stats.maxHealth) {
        stats.currentHealth = stats.maxHealth;
    }
}

void CombatSystem::CombatEntity::addAttack(const std::string& name, const Attack& attack) {
    attacks[name] = attack;
}

void CombatSystem::CombatEntity::removeAttack(const std::string& name) {
    attacks.erase(name);
}

bool CombatSystem::CombatEntity::useAttack(const std::string& name, const sf::Vector2f& target) {
    auto it = attacks.find(name);
    if (it == attacks.end() || !canUseAttack(name)) return false;

    Attack& attack = it->second;
    attack.lastUseTime = 0; // Reset cooldown
    if (attack.onUse) {
        attack.onUse(target);
    }
    return true;
}

bool CombatSystem::CombatEntity::canUseAttack(const std::string& name) const {
    auto it = attacks.find(name);
    if (it == attacks.end()) return false;

    const Attack& attack = it->second;
    return attack.lastUseTime >= attack.cooldown;
}

void CombatSystem::CombatEntity::addStatusEffect(const std::string& name, const StatusEffect& effect) {
    statusEffects[name] = effect;
    if (onStatusEffectApplied) {
        onStatusEffectApplied(name);
    }
}

void CombatSystem::CombatEntity::removeStatusEffect(const std::string& name) {
    auto it = statusEffects.find(name);
    if (it != statusEffects.end()) {
        if (it->second.onEnd) {
            it->second.onEnd(this);
        }
        statusEffects.erase(it);
    }
}

bool CombatSystem::CombatEntity::hasStatusEffect(const std::string& name) const {
    return statusEffects.find(name) != statusEffects.end();
}

void CombatSystem::CombatEntity::setOnDamageTaken(std::function<void(float, DamageType)> callback) {
    onDamageTaken = callback;
}

void CombatSystem::CombatEntity::setOnDeath(std::function<void()> callback) {
    onDeath = callback;
}

void CombatSystem::CombatEntity::setOnStatusEffectApplied(std::function<void(const std::string&)> callback) {
    onStatusEffectApplied = callback;
}

void CombatSystem::CombatEntity::update(float deltaTime) {
    // Update attack cooldowns
    for (auto& [name, attack] : attacks) {
        attack.lastUseTime += deltaTime;
    }

    // Update status effects
    auto it = statusEffects.begin();
    while (it != statusEffects.end()) {
        StatusEffect& effect = it->second;
        effect.duration -= deltaTime;
        effect.lastTickTime += deltaTime;

        if (effect.lastTickTime >= effect.tickTime) {
            effect.lastTickTime = 0;
            if (effect.onTick) {
                effect.onTick(this);
            }
        }

        if (effect.duration <= 0) {
            if (effect.onEnd) {
                effect.onEnd(this);
            }
            it = statusEffects.erase(it);
        } else {
            ++it;
        }
    }
}

// CombatSystem Implementation
void CombatSystem::addEntity(std::shared_ptr<CombatEntity> entity) {
    entities.push_back(entity);
}

void CombatSystem::removeEntity(CombatEntity* entity) {
    entities.erase(
        std::remove_if(entities.begin(), entities.end(),
            [entity](const auto& ptr) { return ptr.get() == entity; }),
        entities.end()
    );
    teams.erase(entity);
}

void CombatSystem::clearEntities() {
    entities.clear();
    teams.clear();
}

std::vector<CombatSystem::CombatEntity*> CombatSystem::getEntitiesInRange(
    const sf::Vector2f& position, float range) {
    std::vector<CombatEntity*> result;
    float rangeSq = range * range;

    for (const auto& entity : entities) {
        sf::Vector2f diff = entity->getPosition() - position;
        float distSq = diff.x * diff.x + diff.y * diff.y;
        if (distSq <= rangeSq) {
            result.push_back(entity.get());
        }
    }

    return result;
}

std::vector<CombatSystem::CombatEntity*> CombatSystem::getEntitiesInArea(
    const sf::Vector2f& center, float radius) {
    return getEntitiesInRange(center, radius);
}

CombatSystem::CombatEntity* CombatSystem::getClosestEntity(
    const sf::Vector2f& position, float maxRange) {
    CombatEntity* closest = nullptr;
    float closestDistSq = maxRange >= 0 ? maxRange * maxRange : std::numeric_limits<float>::max();

    for (const auto& entity : entities) {
        sf::Vector2f diff = entity->getPosition() - position;
        float distSq = diff.x * diff.x + diff.y * diff.y;
        if (distSq < closestDistSq) {
            closest = entity.get();
            closestDistSq = distSq;
        }
    }

    return closest;
}

float CombatSystem::calculateDamage(const CombatStats& attacker, const CombatStats& defender,
                                  float baseDamage, DamageType type) {
    float damage = baseDamage;

    // Apply attacker's stats
    if (type == DamageType::Physical) {
        damage *= (1.0f + attacker.attack / 100.0f);
    } else if (type != DamageType::True) {
        damage *= (1.0f + attacker.magicAttack / 100.0f);
    }

    // Apply defender's stats
    if (type == DamageType::Physical) {
        damage /= (1.0f + defender.defense / 100.0f);
    } else if (type != DamageType::True) {
        damage /= (1.0f + defender.magicDefense / 100.0f);
    }

    // Critical hit calculation
    if (static_cast<float>(rand()) / RAND_MAX < attacker.criticalChance) {
        damage *= attacker.criticalMultiplier;
    }

    return damage;
}

void CombatSystem::setTeam(CombatEntity* entity, int team) {
    teams[entity] = team;
}

bool CombatSystem::areEnemies(CombatEntity* a, CombatEntity* b) const {
    auto teamA = teams.find(a);
    auto teamB = teams.find(b);
    
    if (teamA == teams.end() || teamB == teams.end()) {
        return true; // Si alguno no tiene equipo, son enemigos por defecto
    }
    
    return teamA->second != teamB->second;
}

void CombatSystem::update(float deltaTime) {
    for (auto& entity : entities) {
        entity->update(deltaTime);
    }
}