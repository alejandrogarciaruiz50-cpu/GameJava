#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <functional>
#include <memory>

class AchievementSystem {
public:
    enum class Rarity {
        Common,
        Uncommon,
        Rare,
        Epic,
        Legendary
    };

    struct Reward {
        std::string type;
        std::string id;
        float value;
    };

    struct Progress {
        float current;
        float target;
        bool completed;
        bool claimed;
    };

    struct Achievement {
        std::string id;
        std::string name;
        std::string description;
        Rarity rarity;
        std::vector<Reward> rewards;
        Progress progress;
        bool hidden;
        bool secret;
        std::function<void()> onComplete;
        std::function<void()> onClaim;
    };

    static AchievementSystem& getInstance() {
        static AchievementSystem instance;
        return instance;
    }

    // Gestión de logros
    void registerAchievement(const Achievement& achievement);
    bool hasAchievement(const std::string& id) const;
    const Achievement* getAchievement(const std::string& id) const;
    std::vector<const Achievement*> getAllAchievements() const;
    std::vector<const Achievement*> getCompletedAchievements() const;
    std::vector<const Achievement*> getUncompletedAchievements() const;
    std::vector<const Achievement*> getClaimableAchievements() const;

    // Progreso de logros
    void updateProgress(const std::string& id, float progress);
    void setProgress(const std::string& id, float progress);
    float getProgress(const std::string& id) const;
    bool isCompleted(const std::string& id) const;
    bool isClaimed(const std::string& id) const;

    // Reclamación de recompensas
    bool canClaim(const std::string& id) const;
    bool claimRewards(const std::string& id);
    std::vector<Reward> getPendingRewards() const;

    // Estadísticas
    int getTotalAchievements() const;
    int getCompletedCount() const;
    float getCompletionPercentage() const;
    int getPoints() const;

    // Sistema de guardado
    void saveProgress(const std::string& filename) const;
    bool loadProgress(const std::string& filename);
    void reset();

    // Callbacks para recompensas
    using RewardCallback = std::function<void(const Reward&)>;
    void registerRewardCallback(const std::string& type, RewardCallback callback);

private:
    AchievementSystem() = default;
    AchievementSystem(const AchievementSystem&) = delete;
    AchievementSystem& operator=(const AchievementSystem&) = delete;

    std::unordered_map<std::string, Achievement> achievements;
    std::unordered_map<std::string, RewardCallback> rewardCallbacks;
    std::vector<Reward> pendingRewards;

    void checkCompletion(Achievement& achievement);
    void processRewards(const std::vector<Reward>& rewards);
};