#include "ResourceSystem.hpp"
#include <algorithm>
#include <filesystem>

namespace fs = std::filesystem;

void ResourceSystem::unloadResource(const std::string& name) {
    resources.erase(name);
}

void ResourceSystem::reloadResource(const std::string& name) {
    auto it = resources.find(name);
    if (it == resources.end()) return;

    ResourceEntry& entry = it->second;
    const std::string& path = entry.info.path;

    // Check if file exists
    if (!fs::exists(basePath + path)) {
        if (!entry.info.persistent) {
            resources.erase(it);
        }
        return;
    }

    // Check file type and reload
    if (entry.type_info == std::type_index(typeid(sf::Texture))) {
        auto texture = std::any_cast<std::shared_ptr<sf::Texture>>(entry.resource);
        texture->loadFromFile(basePath + path);
    }
    else if (entry.type_info == std::type_index(typeid(sf::SoundBuffer))) {
        auto sound = std::any_cast<std::shared_ptr<sf::SoundBuffer>>(entry.resource);
        sound->loadFromFile(basePath + path);
    }
    else if (entry.type_info == std::type_index(typeid(sf::Font))) {
        auto font = std::any_cast<std::shared_ptr<sf::Font>>(entry.resource);
        font->loadFromFile(basePath + path);
    }
    else if (entry.type_info == std::type_index(typeid(sf::Shader))) {
        auto shader = std::any_cast<std::shared_ptr<sf::Shader>>(entry.resource);
        // Reload based on shader type (vertex, fragment, or geometry)
        // This would require additional tracking of shader type
    }

    // Update last modified time
    entry.info.lastModified = fs::last_write_time(basePath + path).time_since_epoch().count();
}

void ResourceSystem::reloadModifiedResources() {
    if (!hotReloadingEnabled) return;

    for (auto& [name, entry] : resources) {
        const std::string& path = entry.info.path;
        if (!fs::exists(basePath + path)) {
            if (!entry.info.persistent) {
                resources.erase(name);
            }
            continue;
        }

        auto lastModified = fs::last_write_time(basePath + path).time_since_epoch().count();
        if (lastModified > entry.info.lastModified) {
            reloadResource(name);
        }
    }
}

void ResourceSystem::clearNonPersistentResources() {
    auto it = resources.begin();
    while (it != resources.end()) {
        if (!it->second.info.persistent) {
            it = resources.erase(it);
        } else {
            ++it;
        }
    }
}

void ResourceSystem::clearAllResources() {
    resources.clear();
}

bool ResourceSystem::enableHotReloading(bool enable) {
    hotReloadingEnabled = enable;
    return hotReloadingEnabled;
}

const ResourceSystem::ResourceInfo* ResourceSystem::getResourceInfo(const std::string& name) const {
    auto it = resources.find(name);
    return it != resources.end() ? &it->second.info : nullptr;
}

std::vector<std::string> ResourceSystem::getResourceNames(ResourceType type) const {
    std::vector<std::string> names;
    for (const auto& [name, entry] : resources) {
        if (entry.info.type == type) {
            names.push_back(name);
        }
    }
    return names;
}

size_t ResourceSystem::getResourceCount(ResourceType type) const {
    return std::count_if(resources.begin(), resources.end(),
        [type](const auto& pair) { return pair.second.info.type == type; });
}

size_t ResourceSystem::getTotalMemoryUsage() const {
    size_t total = 0;

    for (const auto& [name, entry] : resources) {
        if (entry.type_info == std::type_index(typeid(sf::Texture))) {
            auto texture = std::any_cast<std::shared_ptr<sf::Texture>>(entry.resource);
            total += texture->getSize().x * texture->getSize().y * 4; // 4 bytes per pixel (RGBA)
        }
        else if (entry.type_info == std::type_index(typeid(sf::SoundBuffer))) {
            auto sound = std::any_cast<std::shared_ptr<sf::SoundBuffer>>(entry.resource);
            total += sound->getSampleCount() * sizeof(sf::Int16); // 16-bit samples
        }
        // Add other resource types as needed
    }

    return total;
}