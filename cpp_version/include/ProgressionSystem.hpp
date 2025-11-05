#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <memory>
#include <functional>

class ProgressionSystem {
public:
    // Sistema de niveles
    struct LevelData {
        int level;
        float experienceRequired;
        std::unordered_map<std::string, float> rewards;
        std::function<void()> onLevelUp;
    };

    // Sistema de habilidades
    struct SkillNode {
        std::string id;
        std::string name;
        std::string description;
        int requiredLevel;
        std::vector<std::string> prerequisites;
        std::unordered_map<std::string, float> costs;
        bool unlocked;
        bool active;
        std::function<void()> onUnlock;
        std::function<void()> onActivate;
        std::function<void()> onDeactivate;
    };

    // Sistema de atributos
    struct Attribute {
        std::string name;
        float baseValue;
        float currentValue;
        float minValue;
        float maxValue;
        float growthRate;
        std::function<void(float)> onValueChanged;
    };

    // Sistema de mejoras
    struct Upgrade {
        std::string id;
        std::string name;
        std::string description;
        int level;
        int maxLevel;
        std::unordered_map<std::string, float> costs;
        std::unordered_map<std::string, float> benefits;
        std::function<void(int)> onUpgrade;
    };

    static ProgressionSystem& getInstance() {
        static ProgressionSystem instance;
        return instance;
    }

    // Gestión de experiencia y niveles
    void addExperience(float amount);
    bool canLevelUp() const;
    void levelUp();
    int getCurrentLevel() const { return currentLevel; }
    float getCurrentExperience() const { return currentExperience; }
    float getExperienceToNextLevel() const;
    const LevelData* getCurrentLevelData() const;
    void setLevelData(int level, const LevelData& data);

    // Gestión de habilidades
    void addSkillNode(const SkillNode& node);
    bool canUnlockSkill(const std::string& skillId) const;
    bool unlockSkill(const std::string& skillId);
    bool activateSkill(const std::string& skillId);
    bool deactivateSkill(const std::string& skillId);
    const SkillNode* getSkillNode(const std::string& skillId) const;
    std::vector<const SkillNode*> getAvailableSkills() const;
    std::vector<const SkillNode*> getUnlockedSkills() const;
    std::vector<const SkillNode*> getActiveSkills() const;

    // Gestión de atributos
    void addAttribute(const std::string& name, const Attribute& attribute);
    void modifyAttribute(const std::string& name, float value);
    void setAttributeBase(const std::string& name, float value);
    float getAttributeValue(const std::string& name) const;
    float getAttributeBase(const std::string& name) const;
    void updateAttributes();

    // Gestión de mejoras
    void addUpgrade(const Upgrade& upgrade);
    bool canUpgrade(const std::string& upgradeId) const;
    bool applyUpgrade(const std::string& upgradeId);
    const Upgrade* getUpgrade(const std::string& upgradeId) const;
    std::vector<const Upgrade*> getAvailableUpgrades() const;

    // Gestión de recursos
    void addResource(const std::string& name, float amount);
    bool hasResource(const std::string& name, float amount) const;
    void consumeResource(const std::string& name, float amount);
    float getResource(const std::string& name) const;

    // Sistema de guardado
    void saveProgress(const std::string& filename) const;
    bool loadProgress(const std::string& filename);
    void reset();

private:
    ProgressionSystem()
        : currentLevel(1)
        , currentExperience(0.0f)
    {}
    
    ProgressionSystem(const ProgressionSystem&) = delete;
    ProgressionSystem& operator=(const ProgressionSystem&) = delete;

    int currentLevel;
    float currentExperience;
    std::unordered_map<int, LevelData> levelData;
    std::unordered_map<std::string, SkillNode> skillNodes;
    std::unordered_map<std::string, Attribute> attributes;
    std::unordered_map<std::string, Upgrade> upgrades;
    std::unordered_map<std::string, float> resources;

    bool checkPrerequisites(const SkillNode& node) const;
    bool checkCosts(const std::unordered_map<std::string, float>& costs) const;
    void applyCosts(const std::unordered_map<std::string, float>& costs);
};