#ifndef SOUND_SYSTEM_HPP
#define SOUND_SYSTEM_HPP

#include <SFML/Audio.hpp>
#include <string>
#include <map>
#include <memory>
#include <vector>

class SoundSystem {
public:
    enum class TrackType {
        MUSIC,
        SOUND_EFFECT,
        VOICE
    };

    struct AudioTrack {
        std::unique_ptr<sf::Sound> sound;
        std::unique_ptr<sf::Music> music;
        TrackType type;
        float volume;
        bool isLooping;
        std::string state;
    };

    static SoundSystem& getInstance() {
        static SoundSystem instance;
        return instance;
    }

    // Resource Management
    void loadSound(const std::string& id, const std::string& filePath);
    void loadMusic(const std::string& id, const std::string& filePath);
    
    // Playback Control
    void play(const std::string& id, TrackType type = TrackType::SOUND_EFFECT);
    void stop(const std::string& id);
    void pause(const std::string& id);
    void resume(const std::string& id);
    void stopAll();
    
    // Volume Control
    void setVolume(const std::string& id, float volume);
    void setMasterVolume(float volume);
    void setTypeVolume(TrackType type, float volume);
    
    // Track State
    void setState(const std::string& id, const std::string& state);
    std::string getState(const std::string& id) const;
    bool isPlaying(const std::string& id) const;
    
    // Track Properties
    void setLoop(const std::string& id, bool loop);
    void setPitch(const std::string& id, float pitch);
    void setPosition(const std::string& id, float x, float y, float z);

    // Cleanup
    void cleanup();

private:
    SoundSystem();
    ~SoundSystem();
    SoundSystem(const SoundSystem&) = delete;
    SoundSystem& operator=(const SoundSystem&) = delete;

    std::map<std::string, std::shared_ptr<sf::SoundBuffer>> soundBuffers;
    std::map<std::string, AudioTrack> tracks;
    
    float masterVolume;
    std::map<TrackType, float> typeVolumes;
    
    AudioTrack* getTrack(const std::string& id);
    const AudioTrack* getTrack(const std::string& id) const;
    float calculateFinalVolume(const AudioTrack& track) const;
};

#endif // SOUND_SYSTEM_HPP