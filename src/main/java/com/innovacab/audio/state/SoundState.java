package com.innovacab.audio.state;

/**
 * Representa el estado actual de una pista de audio y sus parámetros
 */
public class SoundState {
    private String trackId;
    private double volume;
    private boolean isPlaying;
    private boolean isPaused;
    private double pan;
    private double pitch;
    private boolean isLooping;

    public SoundState(String trackId) {
        this.trackId = trackId;
        this.volume = 1.0;
        this.isPlaying = false;
        this.isPaused = false;
        this.pan = 0.0;
        this.pitch = 1.0;
        this.isLooping = false;
    }

    // Getters y setters
    public String getTrackId() { return trackId; }
    public void setTrackId(String trackId) { this.trackId = trackId; }
    
    public double getVolume() { return volume; }
    public void setVolume(double volume) { this.volume = Math.max(0, Math.min(1, volume)); }
    
    public boolean isPlaying() { return isPlaying; }
    public void setPlaying(boolean playing) { isPlaying = playing; }
    
    public boolean isPaused() { return isPaused; }
    public void setPaused(boolean paused) { isPaused = paused; }
    
    public double getPan() { return pan; }
    public void setPan(double pan) { this.pan = Math.max(-1, Math.min(1, pan)); }
    
    public double getPitch() { return pitch; }
    public void setPitch(double pitch) { this.pitch = Math.max(0.5, Math.min(2.0, pitch)); }
    
    public boolean isLooping() { return isLooping; }
    public void setLooping(boolean looping) { isLooping = looping; }

    @Override
    public String toString() {
        return String.format("SoundState[track=%s, vol=%.2f, playing=%b, paused=%b, pan=%.2f, pitch=%.2f, loop=%b]",
            trackId, volume, isPlaying, isPaused, pan, pitch, isLooping);
    }
}