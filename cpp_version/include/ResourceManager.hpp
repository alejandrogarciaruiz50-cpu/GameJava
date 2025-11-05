#ifndef RESOURCE_MANAGER_HPP
#define RESOURCE_MANAGER_HPP

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <memory>
#include <map>
#include <functional>

class ResourceManager {
public:
    static ResourceManager& getInstance() {
        static ResourceManager instance;
        return instance;
    }

    // Texture Management
    void loadTexture(const std::string& id, const std::string& filePath);
    sf::Texture& getTexture(const std::string& id);
    void removeTexture(const std::string& id);

    // Sound Management
    void loadSoundBuffer(const std::string& id, const std::string& filePath);
    sf::SoundBuffer& getSoundBuffer(const std::string& id);
    void removeSoundBuffer(const std::string& id);

    // Font Management
    void loadFont(const std::string& id, const std::string& filePath);
    sf::Font& getFont(const std::string& id);
    void removeFont(const std::string& id);

    // Shader Management
    void loadShader(const std::string& id, const std::string& vertexPath, const std::string& fragmentPath);
    sf::Shader& getShader(const std::string& id);
    void removeShader(const std::string& id);

    // Resource Loading Status
    bool isLoaded(const std::string& id) const;
    void setLoadingCallback(std::function<void(const std::string&, float)> callback);
    
    // Resource Groups
    void createResourceGroup(const std::string& groupId);
    void addToGroup(const std::string& groupId, const std::string& resourceId);
    void loadGroup(const std::string& groupId);
    void unloadGroup(const std::string& groupId);

    // Memory Management
    void cleanup();
    void unloadUnused();
    size_t getMemoryUsage() const;

private:
    ResourceManager() = default;
    ~ResourceManager() { cleanup(); }
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;

    struct ResourceInfo {
        std::string type;
        std::string filePath;
        size_t lastUsed;
        bool loaded;
    };

    std::map<std::string, std::unique_ptr<sf::Texture>> textures;
    std::map<std::string, std::unique_ptr<sf::SoundBuffer>> soundBuffers;
    std::map<std::string, std::unique_ptr<sf::Font>> fonts;
    std::map<std::string, std::unique_ptr<sf::Shader>> shaders;
    std::map<std::string, ResourceInfo> resourceInfo;
    std::map<std::string, std::vector<std::string>> resourceGroups;

    std::function<void(const std::string&, float)> loadingCallback;

    void updateUsageTimestamp(const std::string& id);
    void checkResource(const std::string& id) const;
    template<typename T>
    T& getResource(const std::string& id, const std::map<std::string, std::unique_ptr<T>>& container);
};

#endif // RESOURCE_MANAGER_HPP