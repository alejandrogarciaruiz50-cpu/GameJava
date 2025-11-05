#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <functional>
#include <chrono>

class SaveSystem {
public:
    struct SaveSlot {
        int id;
        std::string name;
        std::string description;
        std::chrono::system_clock::time_point timestamp;
        std::unordered_map<std::string, std::string> metadata;
        bool isAutosave;
        bool isQuicksave;
    };

    struct SaveData {
        std::unordered_map<std::string, std::string> gameState;
        std::unordered_map<std::string, std::string> playerData;
        std::unordered_map<std::string, std::string> worldData;
        std::unordered_map<std::string, std::string> inventoryData;
        std::unordered_map<std::string, std::string> questData;
        std::unordered_map<std::string, std::string> achievementData;
        std::unordered_map<std::string, std::string> statisticsData;
        std::unordered_map<std::string, std::string> settingsData;
    };

    static SaveSystem& getInstance() {
        static SaveSystem instance;
        return instance;
    }

    // Configuración del sistema
    void initialize(const std::string& savePath);
    void setAutosaveInterval(std::chrono::minutes interval);
    void setMaxQuicksaves(int count);
    void setMaxAutosaves(int count);
    void setCompressionEnabled(bool enabled);
    void setEncryptionEnabled(bool enabled);

    // Gestión de slots de guardado
    SaveSlot createSaveSlot(const std::string& name, const std::string& description = "");
    bool deleteSaveSlot(int slotId);
    SaveSlot* getSaveSlot(int slotId);
    std::vector<SaveSlot> getAllSaveSlots();
    std::vector<SaveSlot> getAutosaves();
    std::vector<SaveSlot> getQuicksaves();
    void cleanupOldSaves();

    // Operaciones de guardado
    bool saveGame(int slotId);
    bool loadGame(int slotId);
    bool quicksave();
    bool quickload();
    bool autosave();
    void scheduleAutosave();
    bool exportSave(int slotId, const std::string& path);
    bool importSave(const std::string& path);

    // Registro de datos para guardado
    void registerGameState(const std::string& key, const std::string& value);
    void registerPlayerData(const std::string& key, const std::string& value);
    void registerWorldData(const std::string& key, const std::string& value);
    void registerInventoryData(const std::string& key, const std::string& value);
    void registerQuestData(const std::string& key, const std::string& value);
    void registerAchievementData(const std::string& key, const std::string& value);
    void registerStatisticsData(const std::string& key, const std::string& value);
    void registerSettingsData(const std::string& key, const std::string& value);

    // Callbacks
    using PreSaveCallback = std::function<void(SaveData&)>;
    using PostSaveCallback = std::function<void(bool)>;
    using PreLoadCallback = std::function<void(const SaveData&)>;
    using PostLoadCallback = std::function<void(bool)>;

    void registerPreSaveCallback(PreSaveCallback callback);
    void registerPostSaveCallback(PostSaveCallback callback);
    void registerPreLoadCallback(PreLoadCallback callback);
    void registerPostLoadCallback(PostLoadCallback callback);

    // Estado del sistema
    bool isSaving() const;
    bool isLoading() const;
    bool hasAutosave() const;
    bool hasQuicksave() const;
    std::string getLastError() const;

private:
    SaveSystem() = default;
    SaveSystem(const SaveSystem&) = delete;
    SaveSystem& operator=(const SaveSystem&) = delete;

    std::string savePath;
    std::chrono::minutes autosaveInterval;
    int maxQuicksaves;
    int maxAutosaves;
    bool compressionEnabled;
    bool encryptionEnabled;
    std::string lastError;

    std::unordered_map<int, SaveSlot> saveSlots;
    SaveData currentSaveData;
    
    std::vector<PreSaveCallback> preSaveCallbacks;
    std::vector<PostSaveCallback> postSaveCallbacks;
    std::vector<PreLoadCallback> preLoadCallbacks;
    std::vector<PostLoadCallback> postLoadCallbacks;

    bool saving;
    bool loading;

    std::string generateSavePath(int slotId) const;
    bool writeSaveFile(const std::string& path, const SaveData& data);
    bool readSaveFile(const std::string& path, SaveData& data);
    void compressSaveData(std::string& data);
    void decompressSaveData(std::string& data);
    void encryptSaveData(std::string& data);
    void decryptSaveData(std::string& data);
    void updateSaveSlotMetadata(SaveSlot& slot);
    void cleanupSaves(bool isAutosave);
};