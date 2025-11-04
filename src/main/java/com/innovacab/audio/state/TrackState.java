package com.innovacab.audio.state;

import javafx.beans.property.DoubleProperty;
import javafx.beans.property.SimpleDoubleProperty;
import com.innovacab.audio.curves.TransitionCurve;

public class TrackState {
    public enum State {
        UNLOADED("No cargado en memoria"),
        PREPARED("Cargado y listo"),
        PLAYING("Reproduciendo"),
        PAUSED("Pausado"),
        STOPPING("Deteniéndose"),
        READY("Listo para reproducir");

        private final String description;

        State(String description) {
            this.description = description;
        }

        public String getDescription() {
            return description;
        }
    }

    private State currentState;
    private final DoubleProperty volume;
    private final double defaultVolume;
    private final TransitionCurve fadeInCurve;
    private final TransitionCurve fadeOutCurve;
    private long lastStateChangeTime;
    private long transitionStartTime;
    private double transitionDuration;

    public TrackState(double defaultVolume, 
                     TransitionCurve fadeInCurve,
                     TransitionCurve fadeOutCurve,
                     State initialState) {
        this.defaultVolume = defaultVolume;
        this.volume = new SimpleDoubleProperty(0.0);
        this.fadeInCurve = fadeInCurve;
        this.fadeOutCurve = fadeOutCurve;
        this.currentState = initialState;
        this.lastStateChangeTime = System.currentTimeMillis();
    }

    public State getCurrentState() {
        return currentState;
    }

    public void setState(State newState) {
        if (currentState != newState) {
            currentState = newState;
            lastStateChangeTime = System.currentTimeMillis();
        }
    }

    public DoubleProperty volumeProperty() {
        return volume;
    }

    public double getVolume() {
        return volume.get();
    }

    public void setVolume(double value) {
        volume.set(value);
    }

    public double getDefaultVolume() {
        return defaultVolume;
    }

    public void startTransition(boolean fadeIn, double duration) {
        transitionStartTime = System.currentTimeMillis();
        transitionDuration = duration;
        updateTransition();
    }

    public void updateTransition() {
        if (transitionDuration <= 0) return;

        long currentTime = System.currentTimeMillis();
        double progress = Math.min(1.0, 
            (currentTime - transitionStartTime) / transitionDuration);

        if (currentState == State.PLAYING) {
            double value = fadeInCurve.interpolate(progress);
            setVolume(value * defaultVolume);
        } else if (currentState == State.STOPPING) {
            double value = fadeOutCurve.interpolate(1.0 - progress);
            setVolume(value * defaultVolume);
        }

        if (progress >= 1.0) {
            if (currentState == State.STOPPING) {
                setState(State.READY);
                setVolume(0.0);
            }
            transitionDuration = 0;
        }
    }

    public boolean isPlayable() {
        return currentState == State.READY || 
               currentState == State.PREPARED || 
               currentState == State.PAUSED;
    }

    public boolean isPlaying() {
        return currentState == State.PLAYING;
    }

    public boolean isTransitioning() {
        return transitionDuration > 0;
    }

    public long getTimeInCurrentState() {
        return System.currentTimeMillis() - lastStateChangeTime;
    }

    @Override
    public String toString() {
        return String.format("TrackState[state=%s, volume=%.2f, defaultVolume=%.2f]",
            currentState, getVolume(), defaultVolume);
    }
}