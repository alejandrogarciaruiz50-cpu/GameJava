#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <functional>
#include <chrono>

class StatisticsSystem {
public:
    enum class StatType {
        Integer,
        Float,
        Time,
        Counter,
        Average,
        Percentage,
        Ratio
    };

    struct StatDefinition {
        std::string id;
        std::string name;
        std::string description;
        StatType type;
        std::string category;
        std::string format;
        bool tracked;
        bool displayed;
        float minValue;
        float maxValue;
        std::function<void(float)> onValueChanged;
    };

    struct StatValue {
        float current;
        float minimum;
        float maximum;
        float total;
        int count;
        std::chrono::system_clock::time_point lastUpdated;
    };

    static StatisticsSystem& getInstance() {
        static StatisticsSystem instance;
        return instance;
    }

    // Gestión de definiciones de estadísticas
    void registerStat(const StatDefinition& definition);
    void unregisterStat(const std::string& id);
    const StatDefinition* getStatDefinition(const std::string& id) const;
    std::vector<const StatDefinition*> getAllStatDefinitions() const;
    std::vector<const StatDefinition*> getStatsByCategory(const std::string& category) const;

    // Gestión de valores de estadísticas
    void setStat(const std::string& id, float value);
    void incrementStat(const std::string& id, float amount = 1.0f);
    void decrementStat(const std::string& id, float amount = 1.0f);
    void updateTimeStat(const std::string& id);
    void resetStat(const std::string& id);
    void resetAllStats();

    // Consulta de valores
    float getCurrentValue(const std::string& id) const;
    float getMinimumValue(const std::string& id) const;
    float getMaximumValue(const std::string& id) const;
    float getAverageValue(const std::string& id) const;
    float getTotalValue(const std::string& id) const;
    int getCount(const std::string& id) const;
    std::chrono::system_clock::time_point getLastUpdated(const std::string& id) const;

    // Gestión de categorías
    void addCategory(const std::string& category, const std::string& description);
    void removeCategory(const std::string& category);
    std::vector<std::string> getAllCategories() const;
    std::string getCategoryDescription(const std::string& category) const;

    // Formato y presentación
    std::string formatStat(const std::string& id) const;
    std::string getFormattedValue(const std::string& id) const;
    std::unordered_map<std::string, std::string> getAllFormattedStats() const;

    // Eventos y notificaciones
    void registerValueChangedCallback(const std::string& id, std::function<void(float)> callback);
    void registerMilestoneCallback(const std::string& id, float milestone, std::function<void()> callback);
    void checkMilestones(const std::string& id);

    // Persistencia
    void saveStats(const std::string& filename) const;
    bool loadStats(const std::string& filename);

private:
    StatisticsSystem() = default;
    StatisticsSystem(const StatisticsSystem&) = delete;
    StatisticsSystem& operator=(const StatisticsSystem&) = delete;

    std::unordered_map<std::string, StatDefinition> statDefinitions;
    std::unordered_map<std::string, StatValue> statValues;
    std::unordered_map<std::string, std::string> categories;
    std::unordered_map<std::string, std::vector<std::pair<float, std::function<void()>>>> milestoneCallbacks;

    void updateStatValue(const std::string& id, float value);
    std::string formatValue(float value, const StatDefinition& definition) const;
    void notifyValueChanged(const std::string& id, float newValue);
};