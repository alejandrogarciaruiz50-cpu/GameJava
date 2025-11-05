#include "SoundSystem.hpp"
#include <stdexcept>

SoundSystem::SoundSystem() : masterVolume(1.0f) {
    // Initialize type volumes
    typeVolumes[TrackType::MUSIC] = 1.0f;
    typeVolumes[TrackType::SOUND_EFFECT] = 1.0f;
    typeVolumes[TrackType::VOICE] = 1.0f;
}

SoundSystem::~SoundSystem() {
    cleanup();
}

void SoundSystem::loadSound(const std::string& id, const std::string& filePath) {
    auto buffer = std::make_shared<sf::SoundBuffer>();
    if (!buffer->loadFromFile(filePath)) {
        throw std::runtime_error("Failed to load sound: " + filePath);
    }
    
    soundBuffers[id] = buffer;
    
    AudioTrack track;
    track.sound = std::make_unique<sf::Sound>(*buffer);
    track.type = TrackType::SOUND_EFFECT;
    track.volume = 1.0f;
    track.isLooping = false;
    track.state = "ready";
    
    tracks[id] = std::move(track);
}

void SoundSystem::loadMusic(const std::string& id, const std::string& filePath) {
    AudioTrack track;
    track.music = std::make_unique<sf::Music>();
    if (!track.music->openFromFile(filePath)) {
        throw std::runtime_error("Failed to load music: " + filePath);
    }
    
    track.type = TrackType::MUSIC;
    track.volume = 1.0f;
    track.isLooping = false;
    track.state = "ready";
    
    tracks[id] = std::move(track);
}

void SoundSystem::play(const std::string& id, TrackType type) {
    auto* track = getTrack(id);
    if (!track) return;
    
    track->type = type;
    track->state = "playing";
    
    float volume = calculateFinalVolume(*track);
    
    if (track->sound) {
        track->sound->setVolume(volume * 100);
        track->sound->play();
    } else if (track->music) {
        track->music->setVolume(volume * 100);
        track->music->play();
    }
}

void SoundSystem::stop(const std::string& id) {
    auto* track = getTrack(id);
    if (!track) return;
    
    if (track->sound) {
        track->sound->stop();
    } else if (track->music) {
        track->music->stop();
    }
    track->state = "stopped";
}

void SoundSystem::pause(const std::string& id) {
    auto* track = getTrack(id);
    if (!track) return;
    
    if (track->sound) {
        track->sound->pause();
    } else if (track->music) {
        track->music->pause();
    }
    track->state = "paused";
}

void SoundSystem::resume(const std::string& id) {
    auto* track = getTrack(id);
    if (!track) return;
    
    if ((track->sound && track->sound->getStatus() == sf::Sound::Paused) ||
        (track->music && track->music->getStatus() == sf::Music::Paused)) {
        play(id, track->type);
    }
}

void SoundSystem::stopAll() {
    for (auto& [id, track] : tracks) {
        stop(id);
    }
}

void SoundSystem::setVolume(const std::string& id, float volume) {
    auto* track = getTrack(id);
    if (!track) return;
    
    track->volume = std::clamp(volume, 0.0f, 1.0f);
    float finalVolume = calculateFinalVolume(*track);
    
    if (track->sound) {
        track->sound->setVolume(finalVolume * 100);
    } else if (track->music) {
        track->music->setVolume(finalVolume * 100);
    }
}

void SoundSystem::setMasterVolume(float volume) {
    masterVolume = std::clamp(volume, 0.0f, 1.0f);
    
    // Update all active tracks
    for (auto& [id, track] : tracks) {
        float finalVolume = calculateFinalVolume(track);
        if (track.sound) {
            track.sound->setVolume(finalVolume * 100);
        } else if (track.music) {
            track.music->setVolume(finalVolume * 100);
        }
    }
}

void SoundSystem::setTypeVolume(TrackType type, float volume) {
    typeVolumes[type] = std::clamp(volume, 0.0f, 1.0f);
    
    // Update all tracks of this type
    for (auto& [id, track] : tracks) {
        if (track.type == type) {
            float finalVolume = calculateFinalVolume(track);
            if (track.sound) {
                track.sound->setVolume(finalVolume * 100);
            } else if (track.music) {
                track.music->setVolume(finalVolume * 100);
            }
        }
    }
}

void SoundSystem::setState(const std::string& id, const std::string& state) {
    auto* track = getTrack(id);
    if (track) {
        track->state = state;
    }
}

std::string SoundSystem::getState(const std::string& id) const {
    const auto* track = getTrack(id);
    return track ? track->state : "unknown";
}

bool SoundSystem::isPlaying(const std::string& id) const {
    const auto* track = getTrack(id);
    if (!track) return false;
    
    if (track->sound) {
        return track->sound->getStatus() == sf::Sound::Playing;
    } else if (track->music) {
        return track->music->getStatus() == sf::Music::Playing;
    }
    return false;
}

void SoundSystem::setLoop(const std::string& id, bool loop) {
    auto* track = getTrack(id);
    if (!track) return;
    
    track->isLooping = loop;
    if (track->sound) {
        track->sound->setLoop(loop);
    } else if (track->music) {
        track->music->setLoop(loop);
    }
}

void SoundSystem::setPitch(const std::string& id, float pitch) {
    auto* track = getTrack(id);
    if (!track) return;
    
    if (track->sound) {
        track->sound->setPitch(pitch);
    } else if (track->music) {
        track->music->setPitch(pitch);
    }
}

void SoundSystem::setPosition(const std::string& id, float x, float y, float z) {
    auto* track = getTrack(id);
    if (!track) return;
    
    if (track->sound) {
        track->sound->setPosition(x, y, z);
    } else if (track->music) {
        track->music->setPosition(x, y, z);
    }
}

void SoundSystem::cleanup() {
    stopAll();
    tracks.clear();
    soundBuffers.clear();
}

SoundSystem::AudioTrack* SoundSystem::getTrack(const std::string& id) {
    auto it = tracks.find(id);
    return it != tracks.end() ? &it->second : nullptr;
}

const SoundSystem::AudioTrack* SoundSystem::getTrack(const std::string& id) const {
    auto it = tracks.find(id);
    return it != tracks.end() ? &it->second : nullptr;
}

float SoundSystem::calculateFinalVolume(const AudioTrack& track) const {
    return masterVolume * typeVolumes.at(track.type) * track.volume;
}