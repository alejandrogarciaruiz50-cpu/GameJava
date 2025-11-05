#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <memory>
#include <unordered_map>
#include <functional>
#include <filesystem>
#include <any>
#include <typeindex>

class ResourceSystem {
public:
    enum class ResourceType {
        Texture,
        Sound,
        Music,
        Font,
        Shader,
        Config
    };

    struct ResourceInfo {
        std::string path;
        ResourceType type;
        bool persistent;
        std::time_t lastModified;
        size_t referenceCount;
    };

    static ResourceSystem& getInstance() {
        static ResourceSystem instance;
        return instance;
    }

    // Resource loading
    template<typename T>
    T* loadResource(const std::string& name, const std::string& path, bool persistent = false) {
        std::type_index typeId(typeid(T));
        
        // Check if resource already exists
        if (auto it = resources.find(name); it != resources.end()) {
            if (std::type_index(it->second.type_info) == typeId) {
                return std::any_cast<std::shared_ptr<T>>(it->second.resource).get();
            }
        }

        // Create new resource
        auto resource = std::make_shared<T>();
        if (!loadResourceFromFile(resource.get(), path)) {
            return nullptr;
        }

        // Store resource info
        ResourceInfo info{
            path,
            getResourceType<T>(),
            persistent,
            std::filesystem::last_write_time(path).time_since_epoch().count(),
            1
        };

        // Store resource
        ResourceEntry entry{
            std::type_index(typeid(T)),
            resource,
            info
        };
        resources[name] = entry;

        return resource.get();
    }

    // Resource access
    template<typename T>
    T* getResource(const std::string& name) {
        auto it = resources.find(name);
        if (it != resources.end() && std::type_index(typeid(T)) == it->second.type_info) {
            return std::any_cast<std::shared_ptr<T>>(it->second.resource).get();
        }
        return nullptr;
    }

    // Resource management
    void unloadResource(const std::string& name);
    void reloadResource(const std::string& name);
    void reloadModifiedResources();
    void clearNonPersistentResources();
    void clearAllResources();

    // Resource monitoring
    bool enableHotReloading(bool enable);
    bool isHotReloadingEnabled() const { return hotReloadingEnabled; }
    void setResourcePath(const std::string& path) { basePath = path; }
    const std::string& getResourcePath() const { return basePath; }

    // Resource info
    const ResourceInfo* getResourceInfo(const std::string& name) const;
    std::vector<std::string> getResourceNames(ResourceType type) const;
    size_t getResourceCount(ResourceType type) const;
    size_t getTotalMemoryUsage() const;

private:
    ResourceSystem() : hotReloadingEnabled(false) {}
    ResourceSystem(const ResourceSystem&) = delete;
    ResourceSystem& operator=(const ResourceSystem&) = delete;

    struct ResourceEntry {
        std::type_index type_info;
        std::any resource;
        ResourceInfo info;
    };

    template<typename T>
    static ResourceType getResourceType() {
        if constexpr (std::is_same_v<T, sf::Texture>) return ResourceType::Texture;
        else if constexpr (std::is_same_v<T, sf::SoundBuffer>) return ResourceType::Sound;
        else if constexpr (std::is_same_v<T, sf::Music>) return ResourceType::Music;
        else if constexpr (std::is_same_v<T, sf::Font>) return ResourceType::Font;
        else if constexpr (std::is_same_v<T, sf::Shader>) return ResourceType::Shader;
        else return ResourceType::Config;
    }

    template<typename T>
    bool loadResourceFromFile(T* resource, const std::string& path) {
        if constexpr (std::is_same_v<T, sf::Music>) {
            return resource->openFromFile(basePath + path);
        } else {
            return resource->loadFromFile(basePath + path);
        }
    }

    std::unordered_map<std::string, ResourceEntry> resources;
    std::string basePath;
    bool hotReloadingEnabled;
};