#pragma once

#include <SFML/Audio.hpp>
#include <string>
#include <unordered_map>
#include <memory>
#include <vector>

class AudioSystem {
public:
    enum class SoundCategory {
        Music,
        Effects,
        Voice,
        Ambient
    };

    struct AudioProperties {
        float volume = 1.0f;
        float pitch = 1.0f;
        bool loop = false;
        float minDistance = 1.0f;
        float attenuation = 1.0f;
        sf::Vector3f position = sf::Vector3f(0, 0, 0);
    };

    static AudioSystem& getInstance() {
        static AudioSystem instance;
        return instance;
    }

    // Resource management
    void loadSound(const std::string& name, const std::string& filename, SoundCategory category);
    void loadMusic(const std::string& name, const std::string& filename);
    void unloadSound(const std::string& name);
    void unloadMusic(const std::string& name);
    void unloadAll();

    // Playback control
    void playSound(const std::string& name, const AudioProperties& props = AudioProperties());
    void playMusic(const std::string& name, const AudioProperties& props = AudioProperties());
    void stopSound(const std::string& name);
    void stopAllSounds();
    void pauseSound(const std::string& name);
    void resumeSound(const std::string& name);
    void stopMusic();
    void pauseMusic();
    void resumeMusic();

    // Volume control
    void setMasterVolume(float volume);
    void setCategoryVolume(SoundCategory category, float volume);
    void setSoundVolume(const std::string& name, float volume);
    void setMusicVolume(float volume);

    float getMasterVolume() const { return masterVolume; }
    float getCategoryVolume(SoundCategory category) const;

    // State queries
    bool isSoundPlaying(const std::string& name) const;
    bool isMusicPlaying() const;

    // 3D Audio
    void setListenerPosition(const sf::Vector3f& position);
    void setListenerDirection(const sf::Vector3f& direction);
    void setSoundPosition(const std::string& name, const sf::Vector3f& position);

    // System control
    void update();
    void pause();
    void resume();

private:
    AudioSystem();
    AudioSystem(const AudioSystem&) = delete;
    AudioSystem& operator=(const AudioSystem&) = delete;

    struct SoundInstance {
        std::unique_ptr<sf::SoundBuffer> buffer;
        std::vector<std::unique_ptr<sf::Sound>> sounds;
        SoundCategory category;
    };

    struct MusicInstance {
        std::unique_ptr<sf::Music> music;
        AudioProperties properties;
    };

    std::unordered_map<std::string, SoundInstance> sounds;
    std::unordered_map<std::string, std::unique_ptr<MusicInstance>> music;
    std::unordered_map<SoundCategory, float> categoryVolumes;

    float masterVolume;
    std::string currentMusic;
    bool isPaused;

    // Helper functions
    void updateSoundVolumes();
    void cleanupStoppedSounds();
    float calculateFinalVolume(SoundCategory category, float baseVolume) const;
};