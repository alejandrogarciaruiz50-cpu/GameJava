#include "ResourceManager.hpp"
#include <stdexcept>
#include <chrono>

void ResourceManager::loadTexture(const std::string& id, const std::string& filePath) {
    auto texture = std::make_unique<sf::Texture>();
    if (!texture->loadFromFile(filePath)) {
        throw std::runtime_error("Failed to load texture: " + filePath);
    }
    
    textures[id] = std::move(texture);
    resourceInfo[id] = {"texture", filePath, 
                       std::chrono::system_clock::now().time_since_epoch().count(), true};
    
    if (loadingCallback) {
        loadingCallback(id, 1.0f);
    }
}

sf::Texture& ResourceManager::getTexture(const std::string& id) {
    return getResource(id, textures);
}

void ResourceManager::loadSoundBuffer(const std::string& id, const std::string& filePath) {
    auto buffer = std::make_unique<sf::SoundBuffer>();
    if (!buffer->loadFromFile(filePath)) {
        throw std::runtime_error("Failed to load sound buffer: " + filePath);
    }
    
    soundBuffers[id] = std::move(buffer);
    resourceInfo[id] = {"sound", filePath, 
                       std::chrono::system_clock::now().time_since_epoch().count(), true};
    
    if (loadingCallback) {
        loadingCallback(id, 1.0f);
    }
}

sf::SoundBuffer& ResourceManager::getSoundBuffer(const std::string& id) {
    return getResource(id, soundBuffers);
}

void ResourceManager::loadFont(const std::string& id, const std::string& filePath) {
    auto font = std::make_unique<sf::Font>();
    if (!font->loadFromFile(filePath)) {
        throw std::runtime_error("Failed to load font: " + filePath);
    }
    
    fonts[id] = std::move(font);
    resourceInfo[id] = {"font", filePath, 
                       std::chrono::system_clock::now().time_since_epoch().count(), true};
    
    if (loadingCallback) {
        loadingCallback(id, 1.0f);
    }
}

sf::Font& ResourceManager::getFont(const std::string& id) {
    return getResource(id, fonts);
}

void ResourceManager::loadShader(const std::string& id, const std::string& vertexPath, 
                               const std::string& fragmentPath) {
    auto shader = std::make_unique<sf::Shader>();
    if (!shader->loadFromFile(vertexPath, fragmentPath)) {
        throw std::runtime_error("Failed to load shader: " + vertexPath + ", " + fragmentPath);
    }
    
    shaders[id] = std::move(shader);
    resourceInfo[id] = {"shader", vertexPath + ";" + fragmentPath, 
                       std::chrono::system_clock::now().time_since_epoch().count(), true};
    
    if (loadingCallback) {
        loadingCallback(id, 1.0f);
    }
}

sf::Shader& ResourceManager::getShader(const std::string& id) {
    return getResource(id, shaders);
}

void ResourceManager::removeTexture(const std::string& id) {
    textures.erase(id);
    resourceInfo.erase(id);
}

void ResourceManager::removeSoundBuffer(const std::string& id) {
    soundBuffers.erase(id);
    resourceInfo.erase(id);
}

void ResourceManager::removeFont(const std::string& id) {
    fonts.erase(id);
    resourceInfo.erase(id);
}

void ResourceManager::removeShader(const std::string& id) {
    shaders.erase(id);
    resourceInfo.erase(id);
}

bool ResourceManager::isLoaded(const std::string& id) const {
    auto it = resourceInfo.find(id);
    return it != resourceInfo.end() && it->second.loaded;
}

void ResourceManager::setLoadingCallback(std::function<void(const std::string&, float)> callback) {
    loadingCallback = callback;
}

void ResourceManager::createResourceGroup(const std::string& groupId) {
    resourceGroups[groupId] = std::vector<std::string>();
}

void ResourceManager::addToGroup(const std::string& groupId, const std::string& resourceId) {
    auto it = resourceGroups.find(groupId);
    if (it == resourceGroups.end()) {
        createResourceGroup(groupId);
    }
    resourceGroups[groupId].push_back(resourceId);
}

void ResourceManager::loadGroup(const std::string& groupId) {
    auto it = resourceGroups.find(groupId);
    if (it == resourceGroups.end()) {
        throw std::runtime_error("Resource group not found: " + groupId);
    }
    
    float progress = 0.0f;
    float step = 1.0f / it->second.size();
    
    for (const auto& resourceId : it->second) {
        auto infoIt = resourceInfo.find(resourceId);
        if (infoIt != resourceInfo.end() && !infoIt->second.loaded) {
            if (infoIt->second.type == "texture") {
                loadTexture(resourceId, infoIt->second.filePath);
            } else if (infoIt->second.type == "sound") {
                loadSoundBuffer(resourceId, infoIt->second.filePath);
            } else if (infoIt->second.type == "font") {
                loadFont(resourceId, infoIt->second.filePath);
            }
        }
        progress += step;
        if (loadingCallback) {
            loadingCallback(groupId, progress);
        }
    }
}

void ResourceManager::unloadGroup(const std::string& groupId) {
    auto it = resourceGroups.find(groupId);
    if (it == resourceGroups.end()) {
        return;
    }
    
    for (const auto& resourceId : it->second) {
        removeTexture(resourceId);
        removeSoundBuffer(resourceId);
        removeFont(resourceId);
        removeShader(resourceId);
    }
}

void ResourceManager::cleanup() {
    textures.clear();
    soundBuffers.clear();
    fonts.clear();
    shaders.clear();
    resourceInfo.clear();
    resourceGroups.clear();
}

void ResourceManager::unloadUnused() {
    auto now = std::chrono::system_clock::now().time_since_epoch().count();
    const size_t timeout = 300000; // 5 minutes in milliseconds
    
    for (auto it = resourceInfo.begin(); it != resourceInfo.end();) {
        if (now - it->second.lastUsed > timeout) {
            if (it->second.type == "texture") {
                removeTexture(it->first);
            } else if (it->second.type == "sound") {
                removeSoundBuffer(it->first);
            } else if (it->second.type == "font") {
                removeFont(it->first);
            } else if (it->second.type == "shader") {
                removeShader(it->first);
            }
            it = resourceInfo.erase(it);
        } else {
            ++it;
        }
    }
}

size_t ResourceManager::getMemoryUsage() const {
    size_t total = 0;
    
    for (const auto& [id, texture] : textures) {
        total += texture->getSize().x * texture->getSize().y * 4; // 4 bytes per pixel (RGBA)
    }
    
    for (const auto& [id, buffer] : soundBuffers) {
        total += buffer->getSampleCount() * sizeof(sf::Int16); // 16-bit samples
    }
    
    // Fonts and shaders memory usage is approximated
    total += fonts.size() * 1024 * 1024; // Assume 1MB per font
    total += shaders.size() * 64 * 1024; // Assume 64KB per shader
    
    return total;
}

void ResourceManager::updateUsageTimestamp(const std::string& id) {
    auto it = resourceInfo.find(id);
    if (it != resourceInfo.end()) {
        it->second.lastUsed = std::chrono::system_clock::now().time_since_epoch().count();
    }
}

void ResourceManager::checkResource(const std::string& id) const {
    if (!isLoaded(id)) {
        throw std::runtime_error("Resource not loaded: " + id);
    }
}

template<typename T>
T& ResourceManager::getResource(const std::string& id, 
                              const std::map<std::string, std::unique_ptr<T>>& container) {
    checkResource(id);
    updateUsageTimestamp(id);
    
    auto it = container.find(id);
    if (it == container.end()) {
        throw std::runtime_error("Resource not found: " + id);
    }
    
    return *it->second;
}