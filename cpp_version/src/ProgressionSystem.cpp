#include "ProgressionSystem.hpp"
#include <fstream>
#include <json/json.h>

void ProgressionSystem::addExperience(float amount) {
    currentExperience += amount;
    while (canLevelUp()) {
        levelUp();
    }
}

bool ProgressionSystem::canLevelUp() const {
    auto nextLevelIt = levelData.find(currentLevel + 1);
    if (nextLevelIt == levelData.end()) {
        return false;
    }
    return currentExperience >= nextLevelIt->second.experienceRequired;
}

void ProgressionSystem::levelUp() {
    if (!canLevelUp()) return;

    auto nextLevelIt = levelData.find(currentLevel + 1);
    if (nextLevelIt == levelData.end()) return;

    currentExperience -= nextLevelIt->second.experienceRequired;
    currentLevel++;

    const auto& rewards = nextLevelIt->second.rewards;
    for (const auto& [resource, amount] : rewards) {
        addResource(resource, amount);
    }

    if (nextLevelIt->second.onLevelUp) {
        nextLevelIt->second.onLevelUp();
    }

    updateAttributes();
}

float ProgressionSystem::getExperienceToNextLevel() const {
    auto nextLevelIt = levelData.find(currentLevel + 1);
    if (nextLevelIt == levelData.end()) {
        return 0.0f;
    }
    return nextLevelIt->second.experienceRequired - currentExperience;
}

const ProgressionSystem::LevelData* ProgressionSystem::getCurrentLevelData() const {
    auto it = levelData.find(currentLevel);
    return it != levelData.end() ? &it->second : nullptr;
}

void ProgressionSystem::setLevelData(int level, const LevelData& data) {
    levelData[level] = data;
}

void ProgressionSystem::addSkillNode(const SkillNode& node) {
    skillNodes[node.id] = node;
}

bool ProgressionSystem::canUnlockSkill(const std::string& skillId) const {
    auto it = skillNodes.find(skillId);
    if (it == skillNodes.end() || it->second.unlocked) {
        return false;
    }

    if (currentLevel < it->second.requiredLevel) {
        return false;
    }

    if (!checkPrerequisites(it->second)) {
        return false;
    }

    return checkCosts(it->second.costs);
}

bool ProgressionSystem::unlockSkill(const std::string& skillId) {
    if (!canUnlockSkill(skillId)) {
        return false;
    }

    auto& node = skillNodes[skillId];
    applyCosts(node.costs);
    node.unlocked = true;

    if (node.onUnlock) {
        node.onUnlock();
    }

    return true;
}

bool ProgressionSystem::activateSkill(const std::string& skillId) {
    auto it = skillNodes.find(skillId);
    if (it == skillNodes.end() || !it->second.unlocked || it->second.active) {
        return false;
    }

    it->second.active = true;
    if (it->second.onActivate) {
        it->second.onActivate();
    }

    return true;
}

bool ProgressionSystem::deactivateSkill(const std::string& skillId) {
    auto it = skillNodes.find(skillId);
    if (it == skillNodes.end() || !it->second.active) {
        return false;
    }

    it->second.active = false;
    if (it->second.onDeactivate) {
        it->second.onDeactivate();
    }

    return true;
}

const ProgressionSystem::SkillNode* ProgressionSystem::getSkillNode(const std::string& skillId) const {
    auto it = skillNodes.find(skillId);
    return it != skillNodes.end() ? &it->second : nullptr;
}

std::vector<const ProgressionSystem::SkillNode*> ProgressionSystem::getAvailableSkills() const {
    std::vector<const SkillNode*> available;
    for (const auto& [id, node] : skillNodes) {
        if (!node.unlocked && canUnlockSkill(id)) {
            available.push_back(&node);
        }
    }
    return available;
}

void ProgressionSystem::addAttribute(const std::string& name, const Attribute& attribute) {
    attributes[name] = attribute;
}

void ProgressionSystem::modifyAttribute(const std::string& name, float value) {
    auto it = attributes.find(name);
    if (it == attributes.end()) return;

    auto& attr = it->second;
    float newValue = attr.currentValue + value;
    if (newValue < attr.minValue) newValue = attr.minValue;
    if (newValue > attr.maxValue) newValue = attr.maxValue;

    if (newValue != attr.currentValue) {
        attr.currentValue = newValue;
        if (attr.onValueChanged) {
            attr.onValueChanged(newValue);
        }
    }
}

void ProgressionSystem::updateAttributes() {
    for (auto& [name, attr] : attributes) {
        float newValue = attr.baseValue + (attr.growthRate * (currentLevel - 1));
        if (newValue != attr.currentValue) {
            attr.currentValue = newValue;
            if (attr.onValueChanged) {
                attr.onValueChanged(newValue);
            }
        }
    }
}

void ProgressionSystem::addUpgrade(const Upgrade& upgrade) {
    upgrades[upgrade.id] = upgrade;
}

bool ProgressionSystem::canUpgrade(const std::string& upgradeId) const {
    auto it = upgrades.find(upgradeId);
    if (it == upgrades.end()) {
        return false;
    }

    const auto& upgrade = it->second;
    if (upgrade.level >= upgrade.maxLevel) {
        return false;
    }

    return checkCosts(upgrade.costs);
}

bool ProgressionSystem::applyUpgrade(const std::string& upgradeId) {
    if (!canUpgrade(upgradeId)) {
        return false;
    }

    auto& upgrade = upgrades[upgradeId];
    applyCosts(upgrade.costs);
    upgrade.level++;

    if (upgrade.onUpgrade) {
        upgrade.onUpgrade(upgrade.level);
    }

    return true;
}

void ProgressionSystem::addResource(const std::string& name, float amount) {
    resources[name] += amount;
}

bool ProgressionSystem::hasResource(const std::string& name, float amount) const {
    auto it = resources.find(name);
    return it != resources.end() && it->second >= amount;
}

void ProgressionSystem::consumeResource(const std::string& name, float amount) {
    if (!hasResource(name, amount)) return;
    resources[name] -= amount;
}

float ProgressionSystem::getResource(const std::string& name) const {
    auto it = resources.find(name);
    return it != resources.end() ? it->second : 0.0f;
}

bool ProgressionSystem::checkPrerequisites(const SkillNode& node) const {
    for (const auto& prereq : node.prerequisites) {
        auto it = skillNodes.find(prereq);
        if (it == skillNodes.end() || !it->second.unlocked) {
            return false;
        }
    }
    return true;
}

bool ProgressionSystem::checkCosts(const std::unordered_map<std::string, float>& costs) const {
    for (const auto& [resource, amount] : costs) {
        if (!hasResource(resource, amount)) {
            return false;
        }
    }
    return true;
}

void ProgressionSystem::applyCosts(const std::unordered_map<std::string, float>& costs) {
    for (const auto& [resource, amount] : costs) {
        consumeResource(resource, amount);
    }
}

void ProgressionSystem::saveProgress(const std::string& filename) const {
    Json::Value root;
    
    root["currentLevel"] = currentLevel;
    root["currentExperience"] = currentExperience;

    Json::Value skillsJson;
    for (const auto& [id, node] : skillNodes) {
        Json::Value skillJson;
        skillJson["unlocked"] = node.unlocked;
        skillJson["active"] = node.active;
        skillsJson[id] = skillJson;
    }
    root["skills"] = skillsJson;

    Json::Value attributesJson;
    for (const auto& [name, attr] : attributes) {
        Json::Value attrJson;
        attrJson["baseValue"] = attr.baseValue;
        attrJson["currentValue"] = attr.currentValue;
        attributesJson[name] = attrJson;
    }
    root["attributes"] = attributesJson;

    Json::Value upgradesJson;
    for (const auto& [id, upgrade] : upgrades) {
        Json::Value upgradeJson;
        upgradeJson["level"] = upgrade.level;
        upgradesJson[id] = upgradeJson;
    }
    root["upgrades"] = upgradesJson;

    Json::Value resourcesJson;
    for (const auto& [name, amount] : resources) {
        resourcesJson[name] = amount;
    }
    root["resources"] = resourcesJson;

    std::ofstream file(filename);
    Json::StyledWriter writer;
    file << writer.write(root);
}

bool ProgressionSystem::loadProgress(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    Json::Value root;
    Json::Reader reader;
    if (!reader.parse(file, root)) {
        return false;
    }

    currentLevel = root["currentLevel"].asInt();
    currentExperience = root["currentExperience"].asFloat();

    const auto& skillsJson = root["skills"];
    for (const auto& id : skillsJson.getMemberNames()) {
        auto& node = skillNodes[id];
        node.unlocked = skillsJson[id]["unlocked"].asBool();
        node.active = skillsJson[id]["active"].asBool();
    }

    const auto& attributesJson = root["attributes"];
    for (const auto& name : attributesJson.getMemberNames()) {
        auto& attr = attributes[name];
        attr.baseValue = attributesJson[name]["baseValue"].asFloat();
        attr.currentValue = attributesJson[name]["currentValue"].asFloat();
    }

    const auto& upgradesJson = root["upgrades"];
    for (const auto& id : upgradesJson.getMemberNames()) {
        auto& upgrade = upgrades[id];
        upgrade.level = upgradesJson[id]["level"].asInt();
    }

    const auto& resourcesJson = root["resources"];
    for (const auto& name : resourcesJson.getMemberNames()) {
        resources[name] = resourcesJson[name].asFloat();
    }

    return true;
}

void ProgressionSystem::reset() {
    currentLevel = 1;
    currentExperience = 0.0f;

    for (auto& [id, node] : skillNodes) {
        node.unlocked = false;
        node.active = false;
    }

    for (auto& [name, attr] : attributes) {
        attr.currentValue = attr.baseValue;
    }

    for (auto& [id, upgrade] : upgrades) {
        upgrade.level = 0;
    }

    resources.clear();
}