import javafx.scene.media.*;
import javafx.util.Duration;
import javafx.animation.*;
import java.util.*;
import java.util.concurrent.CompletableFuture;

public class TransitionManager {
    private final SoundSystem soundSystem;
    private final Map<String, AudioTransition> transitions;
    private final Properties audioConfig;
    private GameState currentState;
    private double battleIntensity = 0.0;
    
    public enum GameState {
        INTRO, MENU, CHARACTER_SELECT, BATTLE, VICTORY, DEFEAT, PAUSED
    }
    
    public TransitionManager(SoundSystem soundSystem) {
        this.soundSystem = soundSystem;
        this.transitions = new HashMap<>();
        this.audioConfig = loadAudioConfig();
        initializeTransitions();
    }
    
    private void initializeTransitions() {
        // Intro → Menu
        transitions.put("intro_to_menu", new AudioTransition(
            3000, // duration
            new String[]{"intro_main", "intro_layers"},
            new String[]{"menu_ambient"},
            "menu_whoosh"
        ));
        
        // Menu → Character Select
        transitions.put("menu_to_character", new AudioTransition(
            2000,
            new String[]{"menu_theme"},
            new String[]{"character_select"},
            "character_appear"
        ));
        
        // Character Select → Battle
        transitions.put("character_to_battle", new AudioTransition(
            4000,
            new String[]{"character_select"},
            new String[]{"battle_rock", "battle_electronic"},
            "battle_start"
        ));
    }
    
    public CompletableFuture<Void> transitionTo(GameState newState) {
        if (newState == currentState) {
            return CompletableFuture.completedFuture(null);
        }
        
        String transitionKey = currentState.name().toLowerCase() + "_to_" + 
                             newState.name().toLowerCase();
        AudioTransition transition = transitions.get(transitionKey);
        
        if (transition == null) {
            return CompletableFuture.completedFuture(null);
        }
        
        return transition.execute(soundSystem);
    }
    
    public void updateBattleIntensity(double intensity) {
        this.battleIntensity = intensity;
        updateDynamicMixing();
    }
    
    private void updateDynamicMixing() {
        // Actualizar volúmenes basados en la intensidad
        double musicVolume = lerp(0.7, 1.0, battleIntensity);
        double effectsVolume = lerp(0.8, 1.0, battleIntensity);
        double bassBoost = lerp(2.0, 8.0, battleIntensity);
        
        soundSystem.setMusicVolume(musicVolume);
        soundSystem.setEffectsVolume(effectsVolume);
        updateEqualization(bassBoost);
    }
    
    private void updateEqualization(double bassBoost) {
        // Implementar actualización de EQ en tiempo real
    }
    
    private double lerp(double start, double end, double alpha) {
        return start + (end - start) * alpha;
    }
    
    private class AudioTransition {
        private final int duration;
        private final String[] fadeOutTracks;
        private final String[] fadeInTracks;
        private final String transitionEffect;
        
        public AudioTransition(int duration, String[] fadeOutTracks, 
                             String[] fadeInTracks, String transitionEffect) {
            this.duration = duration;
            this.fadeOutTracks = fadeOutTracks;
            this.fadeInTracks = fadeInTracks;
            this.transitionEffect = transitionEffect;
        }
        
        public CompletableFuture<Void> execute(SoundSystem soundSystem) {
            CompletableFuture<Void> future = new CompletableFuture<>();
            
            // Reproducir efecto de transición
            if (transitionEffect != null) {
                soundSystem.playEffect(SoundSystem.SoundEffect.valueOf(transitionEffect.toUpperCase()));
            }
            
            // Crear timeline para el crossfade
            Timeline timeline = new Timeline();
            
            // Fade out tracks actuales
            for (String track : fadeOutTracks) {
                KeyFrame start = new KeyFrame(Duration.ZERO,
                    new KeyValue(soundSystem.getVolumeProperty(track), 
                               soundSystem.getVolume(track)));
                KeyFrame end = new KeyFrame(Duration.millis(duration),
                    new KeyValue(soundSystem.getVolumeProperty(track), 0.0));
                timeline.getKeyFrames().addAll(start, end);
            }
            
            // Fade in nuevos tracks
            for (String track : fadeInTracks) {
                soundSystem.prepareTrack(track);
                KeyFrame start = new KeyFrame(Duration.ZERO,
                    new KeyValue(soundSystem.getVolumeProperty(track), 0.0));
                KeyFrame end = new KeyFrame(Duration.millis(duration),
                    new KeyValue(soundSystem.getVolumeProperty(track), 
                               soundSystem.getDefaultVolume(track)));
                timeline.getKeyFrames().addAll(start, end);
            }
            
            // Configurar finalización
            timeline.setOnFinished(e -> {
                // Limpiar tracks anteriores
                for (String track : fadeOutTracks) {
                    soundSystem.stopTrack(track);
                }
                future.complete(null);
            });
            
            timeline.play();
            return future;
        }
    }
    
    // Métodos de utilidad para cargar configuración
    private Properties loadAudioConfig() {
        Properties props = new Properties();
        try {
            props.load(getClass().getResourceAsStream("/audio/transitions.yml"));
        } catch (Exception e) {
            System.err.println("Error loading audio transitions config: " + e.getMessage());
        }
        return props;
    }
}