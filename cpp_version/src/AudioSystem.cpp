#include "AudioSystem.hpp"
#include <algorithm>

AudioSystem::AudioSystem()
    : masterVolume(1.0f)
    , isPaused(false)
{
    // Initialize category volumes
    categoryVolumes[SoundCategory::Music] = 1.0f;
    categoryVolumes[SoundCategory::Effects] = 1.0f;
    categoryVolumes[SoundCategory::Voice] = 1.0f;
    categoryVolumes[SoundCategory::Ambient] = 1.0f;
}

void AudioSystem::loadSound(const std::string& name, const std::string& filename, SoundCategory category) {
    SoundInstance instance;
    instance.buffer = std::make_unique<sf::SoundBuffer>();
    
    if (instance.buffer->loadFromFile(filename)) {
        instance.category = category;
        sounds[name] = std::move(instance);
    }
}

void AudioSystem::loadMusic(const std::string& name, const std::string& filename) {
    auto instance = std::make_unique<MusicInstance>();
    instance->music = std::make_unique<sf::Music>();
    
    if (instance->music->openFromFile(filename)) {
        music[name] = std::move(instance);
    }
}

void AudioSystem::unloadSound(const std::string& name) {
    sounds.erase(name);
}

void AudioSystem::unloadMusic(const std::string& name) {
    if (currentMusic == name) {
        stopMusic();
    }
    music.erase(name);
}

void AudioSystem::unloadAll() {
    stopAllSounds();
    stopMusic();
    sounds.clear();
    music.clear();
}

void AudioSystem::playSound(const std::string& name, const AudioProperties& props) {
    auto it = sounds.find(name);
    if (it == sounds.end()) return;

    // Create new sound instance
    auto sound = std::make_unique<sf::Sound>();
    sound->setBuffer(*it->second.buffer);
    sound->setVolume(calculateFinalVolume(it->second.category, props.volume) * 100);
    sound->setPitch(props.pitch);
    sound->setLoop(props.loop);
    sound->setMinDistance(props.minDistance);
    sound->setAttenuation(props.attenuation);
    sound->setPosition(props.position.x, props.position.y, props.position.z);
    sound->play();

    it->second.sounds.push_back(std::move(sound));
}

void AudioSystem::playMusic(const std::string& name, const AudioProperties& props) {
    auto it = music.find(name);
    if (it == music.end()) return;

    stopMusic(); // Stop current music if any
    
    it->second->music->setVolume(calculateFinalVolume(SoundCategory::Music, props.volume) * 100);
    it->second->music->setPitch(props.pitch);
    it->second->music->setLoop(props.loop);
    it->second->music->setPosition(props.position.x, props.position.y, props.position.z);
    it->second->music->play();
    
    it->second->properties = props;
    currentMusic = name;
}

void AudioSystem::stopSound(const std::string& name) {
    auto it = sounds.find(name);
    if (it != sounds.end()) {
        for (auto& sound : it->second.sounds) {
            sound->stop();
        }
        it->second.sounds.clear();
    }
}

void AudioSystem::stopAllSounds() {
    for (auto& [name, instance] : sounds) {
        for (auto& sound : instance.sounds) {
            sound->stop();
        }
        instance.sounds.clear();
    }
}

void AudioSystem::pauseSound(const std::string& name) {
    auto it = sounds.find(name);
    if (it != sounds.end()) {
        for (auto& sound : it->second.sounds) {
            sound->pause();
        }
    }
}

void AudioSystem::resumeSound(const std::string& name) {
    auto it = sounds.find(name);
    if (it != sounds.end()) {
        for (auto& sound : it->second.sounds) {
            sound->play();
        }
    }
}

void AudioSystem::stopMusic() {
    if (!currentMusic.empty()) {
        if (auto it = music.find(currentMusic); it != music.end()) {
            it->second->music->stop();
        }
        currentMusic.clear();
    }
}

void AudioSystem::pauseMusic() {
    if (!currentMusic.empty()) {
        if (auto it = music.find(currentMusic); it != music.end()) {
            it->second->music->pause();
        }
    }
}

void AudioSystem::resumeMusic() {
    if (!currentMusic.empty()) {
        if (auto it = music.find(currentMusic); it != music.end()) {
            it->second->music->play();
        }
    }
}

void AudioSystem::setMasterVolume(float volume) {
    masterVolume = std::clamp(volume, 0.0f, 1.0f);
    updateSoundVolumes();
}

void AudioSystem::setCategoryVolume(SoundCategory category, float volume) {
    categoryVolumes[category] = std::clamp(volume, 0.0f, 1.0f);
    updateSoundVolumes();
}

void AudioSystem::setSoundVolume(const std::string& name, float volume) {
    auto it = sounds.find(name);
    if (it != sounds.end()) {
        for (auto& sound : it->second.sounds) {
            sound->setVolume(calculateFinalVolume(it->second.category, volume) * 100);
        }
    }
}

void AudioSystem::setMusicVolume(float volume) {
    if (!currentMusic.empty()) {
        if (auto it = music.find(currentMusic); it != music.end()) {
            it->second->music->setVolume(calculateFinalVolume(SoundCategory::Music, volume) * 100);
        }
    }
}

float AudioSystem::getCategoryVolume(SoundCategory category) const {
    auto it = categoryVolumes.find(category);
    return it != categoryVolumes.end() ? it->second : 0.0f;
}

bool AudioSystem::isSoundPlaying(const std::string& name) const {
    auto it = sounds.find(name);
    if (it != sounds.end()) {
        return std::any_of(it->second.sounds.begin(), it->second.sounds.end(),
            [](const auto& sound) { return sound->getStatus() == sf::Sound::Playing; });
    }
    return false;
}

bool AudioSystem::isMusicPlaying() const {
    if (!currentMusic.empty()) {
        auto it = music.find(currentMusic);
        return it != music.end() && it->second->music->getStatus() == sf::Music::Playing;
    }
    return false;
}

void AudioSystem::setListenerPosition(const sf::Vector3f& position) {
    sf::Listener::setPosition(position.x, position.y, position.z);
}

void AudioSystem::setListenerDirection(const sf::Vector3f& direction) {
    sf::Listener::setDirection(direction.x, direction.y, direction.z);
}

void AudioSystem::setSoundPosition(const std::string& name, const sf::Vector3f& position) {
    auto it = sounds.find(name);
    if (it != sounds.end()) {
        for (auto& sound : it->second.sounds) {
            sound->setPosition(position.x, position.y, position.z);
        }
    }
}

void AudioSystem::update() {
    cleanupStoppedSounds();
}

void AudioSystem::pause() {
    if (isPaused) return;
    
    for (auto& [name, instance] : sounds) {
        for (auto& sound : instance.sounds) {
            if (sound->getStatus() == sf::Sound::Playing) {
                sound->pause();
            }
        }
    }
    
    if (!currentMusic.empty()) {
        if (auto it = music.find(currentMusic); it != music.end()) {
            if (it->second->music->getStatus() == sf::Music::Playing) {
                it->second->music->pause();
            }
        }
    }
    
    isPaused = true;
}

void AudioSystem::resume() {
    if (!isPaused) return;
    
    for (auto& [name, instance] : sounds) {
        for (auto& sound : instance.sounds) {
            if (sound->getStatus() == sf::Sound::Paused) {
                sound->play();
            }
        }
    }
    
    if (!currentMusic.empty()) {
        if (auto it = music.find(currentMusic); it != music.end()) {
            if (it->second->music->getStatus() == sf::Music::Paused) {
                it->second->music->play();
            }
        }
    }
    
    isPaused = false;
}

void AudioSystem::updateSoundVolumes() {
    // Update all active sounds
    for (auto& [name, instance] : sounds) {
        for (auto& sound : instance.sounds) {
            float baseVolume = sound->getVolume() / 100.0f;
            sound->setVolume(calculateFinalVolume(instance.category, baseVolume) * 100);
        }
    }
    
    // Update current music
    if (!currentMusic.empty()) {
        if (auto it = music.find(currentMusic); it != music.end()) {
            float baseVolume = it->second->properties.volume;
            it->second->music->setVolume(calculateFinalVolume(SoundCategory::Music, baseVolume) * 100);
        }
    }
}

void AudioSystem::cleanupStoppedSounds() {
    for (auto& [name, instance] : sounds) {
        instance.sounds.erase(
            std::remove_if(instance.sounds.begin(), instance.sounds.end(),
                [](const auto& sound) { return sound->getStatus() == sf::Sound::Stopped; }),
            instance.sounds.end()
        );
    }
}

float AudioSystem::calculateFinalVolume(SoundCategory category, float baseVolume) const {
    return masterVolume * getCategoryVolume(category) * baseVolume;
}