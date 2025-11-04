package com.innovacab.audio;

import javafx.scene.media.Media;
import javafx.scene.media.MediaPlayer;
import javafx.scene.media.AudioClip;
import javafx.util.Duration;
import javafx.animation.Timeline;
import javafx.animation.KeyFrame;
import javafx.animation.KeyValue;
import javafx.beans.property.DoubleProperty;
import java.util.*;
import java.net.URL;
import com.innovacab.audio.curves.TransitionCurve;
import com.innovacab.audio.curves.TransitionCurves;
import com.innovacab.audio.state.SoundState;
import com.innovacab.audio.state.TrackState;

public class SoundSystem {
    private static SoundSystem instance;
    private final Map<String, MediaPlayer> musicPlayers;
    private final Map<String, AudioClip> soundEffects;
    private final Map<String, TrackState> trackStates;
    private MediaPlayer currentBattleTrack;
    private MediaPlayer currentAmbientTrack;
    private double masterVolume = 0.8;
    private double musicVolume = 0.6;
    private double effectsVolume = 0.7;
    private final Random random = new Random();
    private final TransitionCurve defaultFadeIn;
    private final TransitionCurve defaultFadeOut;

    // Tipos de música
    public enum MusicType {
        BATTLE_ROCK,
        BATTLE_ELECTRONIC,
        AMBIENT_EPIC,
        MENU_THEME
    }

    // Tipos de efectos de sonido
    public enum SoundEffect {
        ENERGY_BLAST,
        POWER_UP,
        IMPACT_HEAVY,
        IMPACT_LIGHT,
        SPECIAL_ATTACK,
        TELEPORT,
        SHIELD_UP,
        SHIELD_DOWN
    }

    private SoundSystem() {
        musicPlayers = new HashMap<>();
        soundEffects = new HashMap<>();
        trackStates = new HashMap<>();
        defaultFadeIn = TransitionCurves.QUADRATIC_IN;
        defaultFadeOut = p -> Math.pow(p, 0.5); // Curva de raíz cuadrada;
        initializeAudio();
    }

    public static SoundSystem getInstance() {
        if (instance == null) {
            instance = new SoundSystem();
        }
        return instance;
    }

    private void initializeAudio() {
        // Cargar tracks de batalla (Rock)
        loadBattleTrack("battle_rock_1", "/audio/music/heavy_metal_combat.mp3");
        loadBattleTrack("battle_rock_2", "/audio/music/power_metal_fight.mp3");
        loadBattleTrack("battle_rock_3", "/audio/music/epic_guitar_battle.mp3");

        // Cargar tracks de batalla (Electronic)
        loadBattleTrack("battle_electronic_1", "/audio/music/dubstep_combat.mp3");
        loadBattleTrack("battle_electronic_2", "/audio/music/drum_bass_fight.mp3");
        loadBattleTrack("battle_electronic_3", "/audio/music/techno_battle.mp3");

        // Cargar efectos de sonido
        loadSoundEffect(SoundEffect.ENERGY_BLAST, "/audio/effects/energy_blast.wav");
        loadSoundEffect(SoundEffect.POWER_UP, "/audio/effects/power_up.wav");
        loadSoundEffect(SoundEffect.IMPACT_HEAVY, "/audio/effects/impact_heavy.wav");
        loadSoundEffect(SoundEffect.IMPACT_LIGHT, "/audio/effects/impact_light.wav");
        loadSoundEffect(SoundEffect.SPECIAL_ATTACK, "/audio/effects/special_attack.wav");
        loadSoundEffect(SoundEffect.TELEPORT, "/audio/effects/teleport.wav");
        loadSoundEffect(SoundEffect.SHIELD_UP, "/audio/effects/shield_up.wav");
        loadSoundEffect(SoundEffect.SHIELD_DOWN, "/audio/effects/shield_down.wav");
    }

    private void loadBattleTrack(String name, String path) {
        try {
            URL resource = getClass().getResource(path);
            if (resource != null) {
                Media media = new Media(resource.toString());
                MediaPlayer player = new MediaPlayer(media);
                player.setVolume(musicVolume * masterVolume);
                
                // Configurar crossfading y loops
                player.setOnEndOfMedia(() -> {
                    player.seek(Duration.ZERO);
                    player.play();
                });
                
                musicPlayers.put(name, player);
                
                // Crear y configurar el estado de la pista
                SoundState state = new SoundState(name);
                state.setLooping(true);
                trackStates.put(name, new TrackState(musicVolume, defaultFadeIn, defaultFadeOut, TrackState.State.READY));
            }
        } catch (Exception e) {
            System.err.println("Error loading battle track: " + name);
        }
    }

    private void loadSoundEffect(SoundEffect effect, String path) {
        try {
            URL resource = getClass().getResource(path);
            if (resource != null) {
                AudioClip clip = new AudioClip(resource.toString());
                clip.setVolume(effectsVolume * masterVolume);
                soundEffects.put(effect.name(), clip);
            }
        } catch (Exception e) {
            System.err.println("Error loading sound effect: " + effect);
        }
    }

    public void playBattleMusic(MusicType type) {
        stopCurrentBattleTrack();
        
        List<String> availableTracks = new ArrayList<>();
        String prefix = type == MusicType.BATTLE_ROCK ? "battle_rock_" : "battle_electronic_";
        
        musicPlayers.keySet().stream()
                   .filter(key -> key.startsWith(prefix))
                   .forEach(availableTracks::add);
        
        if (!availableTracks.isEmpty()) {
            String selectedTrack = availableTracks.get(random.nextInt(availableTracks.size()));
            currentBattleTrack = musicPlayers.get(selectedTrack);
            
            // Configurar mezcla dinámica
            setupDynamicMixing(currentBattleTrack);
            
            // Iniciar reproducción con fade in
            currentBattleTrack.setVolume(0);
            currentBattleTrack.play();
            fadeIn(currentBattleTrack);
        }
    }

    private void setupDynamicMixing(MediaPlayer player) {
        // Analizar el beat para sincronizar efectos
        player.setAudioSpectrumListener((double timestamp, double duration, float[] magnitudes, float[] phases) -> {
            // Detectar beats fuertes para sincronizar efectos visuales
            float maxMagnitude = -60.0f;
            for (float magnitude : magnitudes) {
                if (magnitude > maxMagnitude) {
                    maxMagnitude = magnitude;
                }
            }
            
            // Trigger visual effects on strong beats
            if (maxMagnitude > -30.0f) {
                // Notificar al sistema de efectos visuales
                onStrongBeat(maxMagnitude);
            }
        });
    }

    private void onStrongBeat(float magnitude) {
        // Este método será llamado cuando se detecte un beat fuerte
        // Puede ser usado para sincronizar efectos visuales con la música
    }

    public void playEffect(SoundEffect effect) {
        AudioClip clip = soundEffects.get(effect.name());
        if (clip != null) {
            clip.play(effectsVolume * masterVolume);
        }
    }

    public void playSpecialAttackSequence() {
        // Secuencia de efectos de sonido para ataques especiales
        Thread sequenceThread = new Thread(() -> {
            playEffect(SoundEffect.POWER_UP);
            try { Thread.sleep(500); } catch (InterruptedException e) {}
            playEffect(SoundEffect.ENERGY_BLAST);
            try { Thread.sleep(300); } catch (InterruptedException e) {}
            playEffect(SoundEffect.IMPACT_HEAVY);
        });
        sequenceThread.start();
    }

    private void stopCurrentBattleTrack() {
        if (currentBattleTrack != null) {
            fadeOut(currentBattleTrack);
        }
    }

    private void fadeIn(MediaPlayer player) {
        Timeline fadeIn = new Timeline(
            new KeyFrame(Duration.seconds(2),
                new KeyValue(player.volumeProperty(), musicVolume * masterVolume)
            )
        );
        fadeIn.play();
    }

    private void fadeOut(MediaPlayer player) {
        Timeline fadeOut = new Timeline(
            new KeyFrame(Duration.seconds(2),
                new KeyValue(player.volumeProperty(), 0)
            )
        );
        fadeOut.setOnFinished(e -> player.stop());
        fadeOut.play();
    }

    public void setMasterVolume(double volume) {
        this.masterVolume = volume;
        updateAllVolumes();
    }

    public void setMusicVolume(double volume) {
        this.musicVolume = volume;
        updateAllVolumes();
    }

    public void setEffectsVolume(double volume) {
        this.effectsVolume = volume;
        updateAllVolumes();
    }

    private void updateAllVolumes() {
        musicPlayers.values().forEach(player -> 
            player.setVolume(musicVolume * masterVolume)
        );
        
        soundEffects.values().forEach(clip -> 
            clip.setVolume(effectsVolume * masterVolume)
        );
    }
}