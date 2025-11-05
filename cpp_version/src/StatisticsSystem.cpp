#include "StatisticsSystem.hpp"
#include <fstream>
#include <json/json.h>
#include <iomanip>
#include <sstream>

void StatisticsSystem::registerStat(const StatDefinition& definition) {
    statDefinitions[definition.id] = definition;
    if (!statValues.contains(definition.id)) {
        statValues[definition.id] = StatValue{
            0.0f, // current
            definition.maxValue, // minimum
            definition.minValue, // maximum
            0.0f, // total
            0, // count
            std::chrono::system_clock::now() // lastUpdated
        };
    }
}

void StatisticsSystem::unregisterStat(const std::string& id) {
    statDefinitions.erase(id);
    statValues.erase(id);
    milestoneCallbacks.erase(id);
}

const StatisticsSystem::StatDefinition* StatisticsSystem::getStatDefinition(const std::string& id) const {
    auto it = statDefinitions.find(id);
    return it != statDefinitions.end() ? &it->second : nullptr;
}

std::vector<const StatisticsSystem::StatDefinition*> StatisticsSystem::getAllStatDefinitions() const {
    std::vector<const StatDefinition*> definitions;
    for (const auto& [id, def] : statDefinitions) {
        if (def.tracked) {
            definitions.push_back(&def);
        }
    }
    return definitions;
}

std::vector<const StatisticsSystem::StatDefinition*> StatisticsSystem::getStatsByCategory(const std::string& category) const {
    std::vector<const StatDefinition*> categoryStats;
    for (const auto& [id, def] : statDefinitions) {
        if (def.tracked && def.category == category) {
            categoryStats.push_back(&def);
        }
    }
    return categoryStats;
}

void StatisticsSystem::setStat(const std::string& id, float value) {
    auto it = statDefinitions.find(id);
    if (it == statDefinitions.end() || !it->second.tracked) {
        return;
    }

    updateStatValue(id, value);
    checkMilestones(id);
}

void StatisticsSystem::incrementStat(const std::string& id, float amount) {
    auto it = statValues.find(id);
    if (it != statValues.end()) {
        setStat(id, it->second.current + amount);
    }
}

void StatisticsSystem::decrementStat(const std::string& id, float amount) {
    incrementStat(id, -amount);
}

void StatisticsSystem::updateTimeStat(const std::string& id) {
    auto it = statValues.find(id);
    if (it != statValues.end()) {
        auto now = std::chrono::system_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::seconds>(
            now - it->second.lastUpdated
        ).count();
        incrementStat(id, static_cast<float>(duration));
        it->second.lastUpdated = now;
    }
}

void StatisticsSystem::resetStat(const std::string& id) {
    auto it = statDefinitions.find(id);
    if (it != statDefinitions.end()) {
        statValues[id] = StatValue{
            0.0f,
            it->second.maxValue,
            it->second.minValue,
            0.0f,
            0,
            std::chrono::system_clock::now()
        };
        notifyValueChanged(id, 0.0f);
    }
}

void StatisticsSystem::resetAllStats() {
    for (const auto& [id, _] : statDefinitions) {
        resetStat(id);
    }
}

float StatisticsSystem::getCurrentValue(const std::string& id) const {
    auto it = statValues.find(id);
    return it != statValues.end() ? it->second.current : 0.0f;
}

float StatisticsSystem::getMinimumValue(const std::string& id) const {
    auto it = statValues.find(id);
    return it != statValues.end() ? it->second.minimum : 0.0f;
}

float StatisticsSystem::getMaximumValue(const std::string& id) const {
    auto it = statValues.find(id);
    return it != statValues.end() ? it->second.maximum : 0.0f;
}

float StatisticsSystem::getAverageValue(const std::string& id) const {
    auto it = statValues.find(id);
    return it != statValues.end() && it->second.count > 0
        ? it->second.total / it->second.count
        : 0.0f;
}

float StatisticsSystem::getTotalValue(const std::string& id) const {
    auto it = statValues.find(id);
    return it != statValues.end() ? it->second.total : 0.0f;
}

int StatisticsSystem::getCount(const std::string& id) const {
    auto it = statValues.find(id);
    return it != statValues.end() ? it->second.count : 0;
}

std::chrono::system_clock::time_point StatisticsSystem::getLastUpdated(const std::string& id) const {
    auto it = statValues.find(id);
    return it != statValues.end() ? it->second.lastUpdated : std::chrono::system_clock::now();
}

void StatisticsSystem::addCategory(const std::string& category, const std::string& description) {
    categories[category] = description;
}

void StatisticsSystem::removeCategory(const std::string& category) {
    categories.erase(category);
}

std::vector<std::string> StatisticsSystem::getAllCategories() const {
    std::vector<std::string> result;
    for (const auto& [category, _] : categories) {
        result.push_back(category);
    }
    return result;
}

std::string StatisticsSystem::getCategoryDescription(const std::string& category) const {
    auto it = categories.find(category);
    return it != categories.end() ? it->second : "";
}

std::string StatisticsSystem::formatStat(const std::string& id) const {
    auto defIt = statDefinitions.find(id);
    if (defIt == statDefinitions.end()) {
        return "";
    }

    auto valueIt = statValues.find(id);
    if (valueIt == statValues.end()) {
        return "";
    }

    const auto& def = defIt->second;
    const auto& value = valueIt->second;

    std::stringstream ss;
    ss << def.name << ": ";

    switch (def.type) {
        case StatType::Integer:
            ss << static_cast<int>(value.current);
            break;
        case StatType::Float:
            ss << std::fixed << std::setprecision(2) << value.current;
            break;
        case StatType::Time: {
            int hours = static_cast<int>(value.current / 3600);
            int minutes = static_cast<int>((value.current - hours * 3600) / 60);
            int seconds = static_cast<int>(value.current - hours * 3600 - minutes * 60);
            ss << hours << "h " << minutes << "m " << seconds << "s";
            break;
        }
        case StatType::Counter:
            ss << value.count;
            break;
        case StatType::Average:
            ss << std::fixed << std::setprecision(2) << getAverageValue(id);
            break;
        case StatType::Percentage:
            ss << std::fixed << std::setprecision(1) << value.current << "%";
            break;
        case StatType::Ratio: {
            float ratio = value.count > 0 ? value.total / value.count : 0.0f;
            ss << std::fixed << std::setprecision(2) << ratio;
            break;
        }
    }

    return ss.str();
}

std::string StatisticsSystem::getFormattedValue(const std::string& id) const {
    auto defIt = statDefinitions.find(id);
    if (defIt == statDefinitions.end()) {
        return "";
    }

    auto valueIt = statValues.find(id);
    if (valueIt == statValues.end()) {
        return "";
    }

    return formatValue(valueIt->second.current, defIt->second);
}

std::unordered_map<std::string, std::string> StatisticsSystem::getAllFormattedStats() const {
    std::unordered_map<std::string, std::string> result;
    for (const auto& [id, def] : statDefinitions) {
        if (def.tracked && def.displayed) {
            result[id] = formatStat(id);
        }
    }
    return result;
}

void StatisticsSystem::registerValueChangedCallback(const std::string& id, std::function<void(float)> callback) {
    auto it = statDefinitions.find(id);
    if (it != statDefinitions.end()) {
        it->second.onValueChanged = callback;
    }
}

void StatisticsSystem::registerMilestoneCallback(const std::string& id, float milestone, std::function<void()> callback) {
    milestoneCallbacks[id].push_back({milestone, callback});
}

void StatisticsSystem::checkMilestones(const std::string& id) {
    auto valueIt = statValues.find(id);
    if (valueIt == statValues.end()) {
        return;
    }

    auto callbackIt = milestoneCallbacks.find(id);
    if (callbackIt == milestoneCallbacks.end()) {
        return;
    }

    float currentValue = valueIt->second.current;
    for (const auto& [milestone, callback] : callbackIt->second) {
        if (currentValue >= milestone) {
            callback();
        }
    }
}

void StatisticsSystem::saveStats(const std::string& filename) const {
    Json::Value root;

    for (const auto& [id, value] : statValues) {
        Json::Value statJson;
        statJson["current"] = value.current;
        statJson["minimum"] = value.minimum;
        statJson["maximum"] = value.maximum;
        statJson["total"] = value.total;
        statJson["count"] = value.count;
        statJson["lastUpdated"] = std::chrono::duration_cast<std::chrono::seconds>(
            value.lastUpdated.time_since_epoch()
        ).count();
        root[id] = statJson;
    }

    std::ofstream file(filename);
    Json::StyledWriter writer;
    file << writer.write(root);
}

bool StatisticsSystem::loadStats(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    Json::Value root;
    Json::Reader reader;
    if (!reader.parse(file, root)) {
        return false;
    }

    for (const auto& id : root.getMemberNames()) {
        auto& value = statValues[id];
        const auto& statJson = root[id];
        
        value.current = statJson["current"].asFloat();
        value.minimum = statJson["minimum"].asFloat();
        value.maximum = statJson["maximum"].asFloat();
        value.total = statJson["total"].asFloat();
        value.count = statJson["count"].asInt();
        value.lastUpdated = std::chrono::system_clock::from_time_t(
            statJson["lastUpdated"].asInt64()
        );
    }

    return true;
}

void StatisticsSystem::updateStatValue(const std::string& id, float value) {
    auto& stat = statValues[id];
    const auto& def = statDefinitions[id];

    // Aplicar límites si están definidos
    if (value < def.minValue) value = def.minValue;
    if (value < stat.minimum) stat.minimum = value;

    if (value > def.maxValue) value = def.maxValue;
    if (value > stat.maximum) stat.maximum = value;

    stat.current = value;
    stat.total += value;
    stat.count++;
    stat.lastUpdated = std::chrono::system_clock::now();

    notifyValueChanged(id, value);
}

std::string StatisticsSystem::formatValue(float value, const StatDefinition& definition) const {
    std::stringstream ss;

    if (!definition.format.empty()) {
        char buffer[256];
        snprintf(buffer, sizeof(buffer), definition.format.c_str(), value);
        return buffer;
    }

    switch (definition.type) {
        case StatType::Integer:
            ss << static_cast<int>(value);
            break;
        case StatType::Float:
            ss << std::fixed << std::setprecision(2) << value;
            break;
        case StatType::Time: {
            int hours = static_cast<int>(value / 3600);
            int minutes = static_cast<int>((value - hours * 3600) / 60);
            int seconds = static_cast<int>(value - hours * 3600 - minutes * 60);
            
            if (hours > 0) {
                ss << hours << "h ";
            }
            if (minutes > 0 || hours > 0) {
                ss << minutes << "m ";
            }
            ss << seconds << "s";
            break;
        }
        case StatType::Counter:
            ss << static_cast<int>(value);
            break;
        case StatType::Average:
            ss << std::fixed << std::setprecision(2) << value;
            break;
        case StatType::Percentage:
            ss << std::fixed << std::setprecision(1) << value << "%";
            break;
        case StatType::Ratio:
            ss << std::fixed << std::setprecision(2) << value;
            break;
    }

    return ss.str();
}

void StatisticsSystem::notifyValueChanged(const std::string& id, float newValue) {
    auto it = statDefinitions.find(id);
    if (it != statDefinitions.end() && it->second.onValueChanged) {
        it->second.onValueChanged(newValue);
    }
}