#include "AchievementSystem.hpp"
#include <fstream>
#include <json/json.h>
#include <algorithm>

void AchievementSystem::registerAchievement(const Achievement& achievement) {
    achievements[achievement.id] = achievement;
}

bool AchievementSystem::hasAchievement(const std::string& id) const {
    return achievements.find(id) != achievements.end();
}

const AchievementSystem::Achievement* AchievementSystem::getAchievement(const std::string& id) const {
    auto it = achievements.find(id);
    return it != achievements.end() ? &it->second : nullptr;
}

std::vector<const AchievementSystem::Achievement*> AchievementSystem::getAllAchievements() const {
    std::vector<const Achievement*> result;
    for (const auto& [id, achievement] : achievements) {
        if (!achievement.secret) {
            result.push_back(&achievement);
        }
    }
    return result;
}

std::vector<const AchievementSystem::Achievement*> AchievementSystem::getCompletedAchievements() const {
    std::vector<const Achievement*> completed;
    for (const auto& [id, achievement] : achievements) {
        if (achievement.progress.completed) {
            completed.push_back(&achievement);
        }
    }
    return completed;
}

std::vector<const AchievementSystem::Achievement*> AchievementSystem::getUncompletedAchievements() const {
    std::vector<const Achievement*> uncompleted;
    for (const auto& [id, achievement] : achievements) {
        if (!achievement.progress.completed && !achievement.secret) {
            uncompleted.push_back(&achievement);
        }
    }
    return uncompleted;
}

std::vector<const AchievementSystem::Achievement*> AchievementSystem::getClaimableAchievements() const {
    std::vector<const Achievement*> claimable;
    for (const auto& [id, achievement] : achievements) {
        if (achievement.progress.completed && !achievement.progress.claimed) {
            claimable.push_back(&achievement);
        }
    }
    return claimable;
}

void AchievementSystem::updateProgress(const std::string& id, float progress) {
    auto it = achievements.find(id);
    if (it == achievements.end()) return;

    auto& achievement = it->second;
    achievement.progress.current += progress;
    checkCompletion(achievement);
}

void AchievementSystem::setProgress(const std::string& id, float progress) {
    auto it = achievements.find(id);
    if (it == achievements.end()) return;

    auto& achievement = it->second;
    achievement.progress.current = progress;
    checkCompletion(achievement);
}

float AchievementSystem::getProgress(const std::string& id) const {
    auto it = achievements.find(id);
    return it != achievements.end() ? it->second.progress.current : 0.0f;
}

bool AchievementSystem::isCompleted(const std::string& id) const {
    auto it = achievements.find(id);
    return it != achievements.end() && it->second.progress.completed;
}

bool AchievementSystem::isClaimed(const std::string& id) const {
    auto it = achievements.find(id);
    return it != achievements.end() && it->second.progress.claimed;
}

bool AchievementSystem::canClaim(const std::string& id) const {
    auto it = achievements.find(id);
    return it != achievements.end() && 
           it->second.progress.completed && 
           !it->second.progress.claimed;
}

bool AchievementSystem::claimRewards(const std::string& id) {
    auto it = achievements.find(id);
    if (!canClaim(id)) return false;

    auto& achievement = it->second;
    processRewards(achievement.rewards);
    achievement.progress.claimed = true;

    if (achievement.onClaim) {
        achievement.onClaim();
    }

    return true;
}

std::vector<AchievementSystem::Reward> AchievementSystem::getPendingRewards() const {
    return pendingRewards;
}

int AchievementSystem::getTotalAchievements() const {
    return static_cast<int>(achievements.size());
}

int AchievementSystem::getCompletedCount() const {
    return static_cast<int>(std::count_if(
        achievements.begin(),
        achievements.end(),
        [](const auto& pair) { return pair.second.progress.completed; }
    ));
}

float AchievementSystem::getCompletionPercentage() const {
    if (achievements.empty()) return 0.0f;
    return (static_cast<float>(getCompletedCount()) / getTotalAchievements()) * 100.0f;
}

int AchievementSystem::getPoints() const {
    int total = 0;
    for (const auto& [id, achievement] : achievements) {
        if (achievement.progress.completed) {
            // Puntos basados en la rareza
            switch (achievement.rarity) {
                case Rarity::Common: total += 5; break;
                case Rarity::Uncommon: total += 10; break;
                case Rarity::Rare: total += 25; break;
                case Rarity::Epic: total += 50; break;
                case Rarity::Legendary: total += 100; break;
            }
        }
    }
    return total;
}

void AchievementSystem::registerRewardCallback(const std::string& type, RewardCallback callback) {
    rewardCallbacks[type] = callback;
}

void AchievementSystem::checkCompletion(Achievement& achievement) {
    if (achievement.progress.completed) return;

    if (achievement.progress.current >= achievement.progress.target) {
        achievement.progress.completed = true;
        
        if (achievement.onComplete) {
            achievement.onComplete();
        }

        // Si no hay recompensas que reclamar, marcarlo como reclamado automáticamente
        if (achievement.rewards.empty()) {
            achievement.progress.claimed = true;
        }
    }
}

void AchievementSystem::processRewards(const std::vector<Reward>& rewards) {
    for (const auto& reward : rewards) {
        auto it = rewardCallbacks.find(reward.type);
        if (it != rewardCallbacks.end()) {
            it->second(reward);
        } else {
            pendingRewards.push_back(reward);
        }
    }
}

void AchievementSystem::saveProgress(const std::string& filename) const {
    Json::Value root;

    for (const auto& [id, achievement] : achievements) {
        Json::Value achievementJson;
        achievementJson["current"] = achievement.progress.current;
        achievementJson["completed"] = achievement.progress.completed;
        achievementJson["claimed"] = achievement.progress.claimed;
        root[id] = achievementJson;
    }

    Json::Value pendingJson(Json::arrayValue);
    for (const auto& reward : pendingRewards) {
        Json::Value rewardJson;
        rewardJson["type"] = reward.type;
        rewardJson["id"] = reward.id;
        rewardJson["value"] = reward.value;
        pendingJson.append(rewardJson);
    }
    root["pendingRewards"] = pendingJson;

    std::ofstream file(filename);
    Json::StyledWriter writer;
    file << writer.write(root);
}

bool AchievementSystem::loadProgress(const std::string& filename) {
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
        if (id == "pendingRewards") continue;

        auto it = achievements.find(id);
        if (it != achievements.end()) {
            auto& progress = it->second.progress;
            const auto& achievementJson = root[id];
            progress.current = achievementJson["current"].asFloat();
            progress.completed = achievementJson["completed"].asBool();
            progress.claimed = achievementJson["claimed"].asBool();
        }
    }

    pendingRewards.clear();
    const auto& pendingJson = root["pendingRewards"];
    for (const auto& rewardJson : pendingJson) {
        Reward reward;
        reward.type = rewardJson["type"].asString();
        reward.id = rewardJson["id"].asString();
        reward.value = rewardJson["value"].asFloat();
        pendingRewards.push_back(reward);
    }

    return true;
}

void AchievementSystem::reset() {
    for (auto& [id, achievement] : achievements) {
        achievement.progress = Progress{0.0f, achievement.progress.target, false, false};
    }
    pendingRewards.clear();
}