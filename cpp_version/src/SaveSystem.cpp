#include "SaveSystem.hpp"
#include <filesystem>
#include <fstream>
#include <json/json.h>
#include <algorithm>
#include <zlib.h>
#include <openssl/aes.h>
#include <openssl/evp.h>

namespace fs = std::filesystem;

void SaveSystem::initialize(const std::string& path) {
    savePath = path;
    if (!fs::exists(path)) {
        fs::create_directories(path);
    }

    // Configuración por defecto
    autosaveInterval = std::chrono::minutes(15);
    maxQuicksaves = 5;
    maxAutosaves = 3;
    compressionEnabled = true;
    encryptionEnabled = true;

    // Cargar slots existentes
    for (const auto& entry : fs::directory_iterator(path)) {
        if (entry.path().extension() == ".sav") {
            SaveData data;
            if (readSaveFile(entry.path().string(), data)) {
                SaveSlot slot;
                slot.id = std::stoi(entry.path().stem().string());
                updateSaveSlotMetadata(slot);
                saveSlots[slot.id] = slot;
            }
        }
    }
}

void SaveSystem::setAutosaveInterval(std::chrono::minutes interval) {
    autosaveInterval = interval;
}

void SaveSystem::setMaxQuicksaves(int count) {
    maxQuicksaves = count;
    cleanupSaves(false);
}

void SaveSystem::setMaxAutosaves(int count) {
    maxAutosaves = count;
    cleanupSaves(true);
}

void SaveSystem::setCompressionEnabled(bool enabled) {
    compressionEnabled = enabled;
}

void SaveSystem::setEncryptionEnabled(bool enabled) {
    encryptionEnabled = enabled;
}

SaveSystem::SaveSlot SaveSystem::createSaveSlot(const std::string& name, const std::string& description) {
    SaveSlot slot;
    slot.id = saveSlots.empty() ? 1 : saveSlots.rbegin()->first + 1;
    slot.name = name;
    slot.description = description;
    slot.timestamp = std::chrono::system_clock::now();
    slot.isAutosave = false;
    slot.isQuicksave = false;

    saveSlots[slot.id] = slot;
    return slot;
}

bool SaveSystem::deleteSaveSlot(int slotId) {
    auto it = saveSlots.find(slotId);
    if (it == saveSlots.end()) {
        lastError = "Save slot not found";
        return false;
    }

    fs::remove(generateSavePath(slotId));
    saveSlots.erase(it);
    return true;
}

SaveSystem::SaveSlot* SaveSystem::getSaveSlot(int slotId) {
    auto it = saveSlots.find(slotId);
    return it != saveSlots.end() ? &it->second : nullptr;
}

std::vector<SaveSystem::SaveSlot> SaveSystem::getAllSaveSlots() {
    std::vector<SaveSlot> slots;
    for (const auto& [id, slot] : saveSlots) {
        slots.push_back(slot);
    }
    std::sort(slots.begin(), slots.end(),
              [](const SaveSlot& a, const SaveSlot& b) {
                  return a.timestamp > b.timestamp;
              });
    return slots;
}

std::vector<SaveSystem::SaveSlot> SaveSystem::getAutosaves() {
    std::vector<SaveSlot> autosaves;
    for (const auto& [id, slot] : saveSlots) {
        if (slot.isAutosave) {
            autosaves.push_back(slot);
        }
    }
    std::sort(autosaves.begin(), autosaves.end(),
              [](const SaveSlot& a, const SaveSlot& b) {
                  return a.timestamp > b.timestamp;
              });
    return autosaves;
}

std::vector<SaveSystem::SaveSlot> SaveSystem::getQuicksaves() {
    std::vector<SaveSlot> quicksaves;
    for (const auto& [id, slot] : saveSlots) {
        if (slot.isQuicksave) {
            quicksaves.push_back(slot);
        }
    }
    std::sort(quicksaves.begin(), quicksaves.end(),
              [](const SaveSlot& a, const SaveSlot& b) {
                  return a.timestamp > b.timestamp;
              });
    return quicksaves;
}

bool SaveSystem::saveGame(int slotId) {
    if (saving) {
        lastError = "Save operation already in progress";
        return false;
    }

    saving = true;

    // Ejecutar callbacks pre-guardado
    for (const auto& callback : preSaveCallbacks) {
        callback(currentSaveData);
    }

    // Escribir archivo de guardado
    bool success = writeSaveFile(generateSavePath(slotId), currentSaveData);

    // Actualizar metadata del slot
    if (success) {
        auto it = saveSlots.find(slotId);
        if (it != saveSlots.end()) {
            updateSaveSlotMetadata(it->second);
        }
    }

    // Ejecutar callbacks post-guardado
    for (const auto& callback : postSaveCallbacks) {
        callback(success);
    }

    saving = false;
    return success;
}

bool SaveSystem::loadGame(int slotId) {
    if (loading) {
        lastError = "Load operation already in progress";
        return false;
    }

    auto it = saveSlots.find(slotId);
    if (it == saveSlots.end()) {
        lastError = "Save slot not found";
        return false;
    }

    loading = true;

    SaveData loadedData;
    bool success = readSaveFile(generateSavePath(slotId), loadedData);

    if (success) {
        // Ejecutar callbacks pre-carga
        for (const auto& callback : preLoadCallbacks) {
            callback(loadedData);
        }

        currentSaveData = loadedData;
    }

    // Ejecutar callbacks post-carga
    for (const auto& callback : postLoadCallbacks) {
        callback(success);
    }

    loading = false;
    return success;
}

bool SaveSystem::quicksave() {
    SaveSlot slot;
    slot.id = saveSlots.empty() ? 1 : saveSlots.rbegin()->first + 1;
    slot.name = "Quicksave " + std::to_string(slot.id);
    slot.isQuicksave = true;
    slot.timestamp = std::chrono::system_clock::now();

    saveSlots[slot.id] = slot;
    cleanupSaves(false);

    return saveGame(slot.id);
}

bool SaveSystem::quickload() {
    auto quicksaves = getQuicksaves();
    if (quicksaves.empty()) {
        lastError = "No quicksave available";
        return false;
    }

    return loadGame(quicksaves[0].id);
}

bool SaveSystem::autosave() {
    SaveSlot slot;
    slot.id = saveSlots.empty() ? 1 : saveSlots.rbegin()->first + 1;
    slot.name = "Autosave " + std::to_string(slot.id);
    slot.isAutosave = true;
    slot.timestamp = std::chrono::system_clock::now();

    saveSlots[slot.id] = slot;
    cleanupSaves(true);

    return saveGame(slot.id);
}

void SaveSystem::scheduleAutosave() {
    // Implementar lógica de programación de autoguardado
    // Esto dependerá del sistema de temporizadores del juego
}

bool SaveSystem::exportSave(int slotId, const std::string& path) {
    auto it = saveSlots.find(slotId);
    if (it == saveSlots.end()) {
        lastError = "Save slot not found";
        return false;
    }

    SaveData data;
    if (!readSaveFile(generateSavePath(slotId), data)) {
        return false;
    }

    return writeSaveFile(path, data);
}

bool SaveSystem::importSave(const std::string& path) {
    SaveData data;
    if (!readSaveFile(path, data)) {
        return false;
    }

    SaveSlot slot = createSaveSlot("Imported Save");
    return writeSaveFile(generateSavePath(slot.id), data);
}

void SaveSystem::registerGameState(const std::string& key, const std::string& value) {
    currentSaveData.gameState[key] = value;
}

void SaveSystem::registerPlayerData(const std::string& key, const std::string& value) {
    currentSaveData.playerData[key] = value;
}

void SaveSystem::registerWorldData(const std::string& key, const std::string& value) {
    currentSaveData.worldData[key] = value;
}

void SaveSystem::registerInventoryData(const std::string& key, const std::string& value) {
    currentSaveData.inventoryData[key] = value;
}

void SaveSystem::registerQuestData(const std::string& key, const std::string& value) {
    currentSaveData.questData[key] = value;
}

void SaveSystem::registerAchievementData(const std::string& key, const std::string& value) {
    currentSaveData.achievementData[key] = value;
}

void SaveSystem::registerStatisticsData(const std::string& key, const std::string& value) {
    currentSaveData.statisticsData[key] = value;
}

void SaveSystem::registerSettingsData(const std::string& key, const std::string& value) {
    currentSaveData.settingsData[key] = value;
}

void SaveSystem::registerPreSaveCallback(PreSaveCallback callback) {
    preSaveCallbacks.push_back(callback);
}

void SaveSystem::registerPostSaveCallback(PostSaveCallback callback) {
    postSaveCallbacks.push_back(callback);
}

void SaveSystem::registerPreLoadCallback(PreLoadCallback callback) {
    preLoadCallbacks.push_back(callback);
}

void SaveSystem::registerPostLoadCallback(PostLoadCallback callback) {
    postLoadCallbacks.push_back(callback);
}

bool SaveSystem::isSaving() const {
    return saving;
}

bool SaveSystem::isLoading() const {
    return loading;
}

bool SaveSystem::hasAutosave() const {
    return !getAutosaves().empty();
}

bool SaveSystem::hasQuicksave() const {
    return !getQuicksaves().empty();
}

std::string SaveSystem::getLastError() const {
    return lastError;
}

std::string SaveSystem::generateSavePath(int slotId) const {
    return (fs::path(savePath) / std::to_string(slotId)).replace_extension(".sav").string();
}

bool SaveSystem::writeSaveFile(const std::string& path, const SaveData& data) {
    Json::Value root;
    
    // Serializar los datos
    for (const auto& [key, value] : data.gameState) {
        root["gameState"][key] = value;
    }
    for (const auto& [key, value] : data.playerData) {
        root["playerData"][key] = value;
    }
    for (const auto& [key, value] : data.worldData) {
        root["worldData"][key] = value;
    }
    for (const auto& [key, value] : data.inventoryData) {
        root["inventoryData"][key] = value;
    }
    for (const auto& [key, value] : data.questData) {
        root["questData"][key] = value;
    }
    for (const auto& [key, value] : data.achievementData) {
        root["achievementData"][key] = value;
    }
    for (const auto& [key, value] : data.statisticsData) {
        root["statisticsData"][key] = value;
    }
    for (const auto& [key, value] : data.settingsData) {
        root["settingsData"][key] = value;
    }

    Json::StyledWriter writer;
    std::string jsonData = writer.write(root);

    if (compressionEnabled) {
        compressSaveData(jsonData);
    }

    if (encryptionEnabled) {
        encryptSaveData(jsonData);
    }

    std::ofstream file(path, std::ios::binary);
    if (!file) {
        lastError = "Could not open file for writing";
        return false;
    }

    file.write(jsonData.c_str(), jsonData.length());
    return true;
}

bool SaveSystem::readSaveFile(const std::string& path, SaveData& data) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        lastError = "Could not open file for reading";
        return false;
    }

    std::string jsonData((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());

    if (encryptionEnabled) {
        decryptSaveData(jsonData);
    }

    if (compressionEnabled) {
        decompressSaveData(jsonData);
    }

    Json::Value root;
    Json::Reader reader;
    if (!reader.parse(jsonData, root)) {
        lastError = "Failed to parse save file";
        return false;
    }

    // Deserializar los datos
    data = SaveData();
    const auto& gameState = root["gameState"];
    for (const auto& key : gameState.getMemberNames()) {
        data.gameState[key] = gameState[key].asString();
    }
    const auto& playerData = root["playerData"];
    for (const auto& key : playerData.getMemberNames()) {
        data.playerData[key] = playerData[key].asString();
    }
    const auto& worldData = root["worldData"];
    for (const auto& key : worldData.getMemberNames()) {
        data.worldData[key] = worldData[key].asString();
    }
    const auto& inventoryData = root["inventoryData"];
    for (const auto& key : inventoryData.getMemberNames()) {
        data.inventoryData[key] = inventoryData[key].asString();
    }
    const auto& questData = root["questData"];
    for (const auto& key : questData.getMemberNames()) {
        data.questData[key] = questData[key].asString();
    }
    const auto& achievementData = root["achievementData"];
    for (const auto& key : achievementData.getMemberNames()) {
        data.achievementData[key] = achievementData[key].asString();
    }
    const auto& statisticsData = root["statisticsData"];
    for (const auto& key : statisticsData.getMemberNames()) {
        data.statisticsData[key] = statisticsData[key].asString();
    }
    const auto& settingsData = root["settingsData"];
    for (const auto& key : settingsData.getMemberNames()) {
        data.settingsData[key] = settingsData[key].asString();
    }

    return true;
}

void SaveSystem::compressSaveData(std::string& data) {
    // Implementar compresión usando zlib
    z_stream zs;
    memset(&zs, 0, sizeof(zs));
    
    if (deflateInit(&zs, Z_BEST_COMPRESSION) != Z_OK) {
        throw std::runtime_error("deflateInit failed");
    }

    zs.next_in = (Bytef*)data.data();
    zs.avail_in = data.size();

    int ret;
    char outbuffer[32768];
    std::string compressed;

    do {
        zs.next_out = reinterpret_cast<Bytef*>(outbuffer);
        zs.avail_out = sizeof(outbuffer);

        ret = deflate(&zs, Z_FINISH);

        if (compressed.size() < zs.total_out) {
            compressed.append(outbuffer, zs.total_out - compressed.size());
        }
    } while (ret == Z_OK);

    deflateEnd(&zs);

    if (ret != Z_STREAM_END) {
        throw std::runtime_error("deflate failed");
    }

    data = compressed;
}

void SaveSystem::decompressSaveData(std::string& data) {
    // Implementar descompresión usando zlib
    z_stream zs;
    memset(&zs, 0, sizeof(zs));

    if (inflateInit(&zs) != Z_OK) {
        throw std::runtime_error("inflateInit failed");
    }

    zs.next_in = (Bytef*)data.data();
    zs.avail_in = data.size();

    int ret;
    char outbuffer[32768];
    std::string decompressed;

    do {
        zs.next_out = reinterpret_cast<Bytef*>(outbuffer);
        zs.avail_out = sizeof(outbuffer);

        ret = inflate(&zs, 0);

        if (decompressed.size() < zs.total_out) {
            decompressed.append(outbuffer, zs.total_out - decompressed.size());
        }
    } while (ret == Z_OK);

    inflateEnd(&zs);

    if (ret != Z_STREAM_END) {
        throw std::runtime_error("inflate failed");
    }

    data = decompressed;
}

void SaveSystem::encryptSaveData(std::string& data) {
    // Implementar encriptación usando OpenSSL
    // Nota: Esta es una implementación básica, en producción se debería
    // usar un sistema más robusto de gestión de claves
    unsigned char key[32];
    unsigned char iv[16];
    // En producción, usar una clave y IV seguros
    memset(key, 0x00, sizeof(key));
    memset(iv, 0x00, sizeof(iv));

    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv);

    std::string encrypted;
    encrypted.resize(data.size() + EVP_MAX_BLOCK_LENGTH);
    int outlen1, outlen2;

    EVP_EncryptUpdate(ctx, (unsigned char*)&encrypted[0], &outlen1,
                     (unsigned char*)&data[0], data.size());
    EVP_EncryptFinal_ex(ctx, (unsigned char*)&encrypted[outlen1], &outlen2);

    encrypted.resize(outlen1 + outlen2);
    data = encrypted;

    EVP_CIPHER_CTX_free(ctx);
}

void SaveSystem::decryptSaveData(std::string& data) {
    // Implementar desencriptación usando OpenSSL
    unsigned char key[32];
    unsigned char iv[16];
    // En producción, usar la misma clave y IV que en encriptación
    memset(key, 0x00, sizeof(key));
    memset(iv, 0x00, sizeof(iv));

    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv);

    std::string decrypted;
    decrypted.resize(data.size());
    int outlen1, outlen2;

    EVP_DecryptUpdate(ctx, (unsigned char*)&decrypted[0], &outlen1,
                     (unsigned char*)&data[0], data.size());
    EVP_DecryptFinal_ex(ctx, (unsigned char*)&decrypted[outlen1], &outlen2);

    decrypted.resize(outlen1 + outlen2);
    data = decrypted;

    EVP_CIPHER_CTX_free(ctx);
}

void SaveSystem::updateSaveSlotMetadata(SaveSlot& slot) {
    slot.timestamp = std::chrono::system_clock::now();
}

void SaveSystem::cleanupSaves(bool isAutosave) {
    std::vector<SaveSlot> saves;
    for (const auto& [id, slot] : saveSlots) {
        if (slot.isAutosave == isAutosave) {
            saves.push_back(slot);
        }
    }

    std::sort(saves.begin(), saves.end(),
              [](const SaveSlot& a, const SaveSlot& b) {
                  return a.timestamp > b.timestamp;
              });

    int maxSaves = isAutosave ? maxAutosaves : maxQuicksaves;
    while (saves.size() > maxSaves) {
        const auto& slot = saves.back();
        deleteSaveSlot(slot.id);
        saves.pop_back();
    }
}