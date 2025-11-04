import javafx.scene.media.*;
import javafx.util.Duration;
import javafx.animation.Timeline;
import javafx.animation.KeyFrame;
import javafx.animation.KeyValue;
import java.util.Properties;
import java.util.concurrent.CompletableFuture;
import java.io.InputStream;

public class IntroSequence {
    private final MediaPlayer mainTrack;
    private final MediaPlayer percussionLayer;
    private final MediaPlayer synthLayer;
    private final Properties audioConfig;
    private final SoundSystem soundSystem;
    private boolean isPlaying = false;

    public IntroSequence() {
        this.soundSystem = SoundSystem.getInstance();
        this.audioConfig = loadAudioConfig();
        
        // Cargar las capas de audio
        mainTrack = loadAudioTrack("/audio/music/intro/epic_intro_main.wav");
        percussionLayer = loadAudioTrack("/audio/music/intro/epic_intro_layer1.wav");
        synthLayer = loadAudioTrack("/audio/music/intro/epic_intro_layer2.wav");
        
        setupAudioLayers();
    }

    private Properties loadAudioConfig() {
        Properties props = new Properties();
        try (InputStream input = getClass().getResourceAsStream("/audio.properties")) {
            props.load(input);
        } catch (Exception e) {
            System.err.println("Error loading audio configuration: " + e.getMessage());
        }
        return props;
    }

    private MediaPlayer loadAudioTrack(String path) {
        try {
            Media media = new Media(getClass().getResource(path).toString());
            MediaPlayer player = new MediaPlayer(media);
            
            // Configurar EQ para cada pista
            setupEqualization(player);
            
            return player;
        } catch (Exception e) {
            System.err.println("Error loading audio track: " + path);
            return null;
        }
    }

    private void setupEqualization(MediaPlayer player) {
        AudioEqualizer equalizer = player.getAudioEqualizer();
        
        // Configurar bandas de EQ según el preset EPIC_INTRO
        String[] bands = audioConfig.getProperty("eq.preset.epic_intro.bands").split(",");
        String[] gains = audioConfig.getProperty("eq.preset.epic_intro.gains").split(",");
        
        for (int i = 0; i < bands.length; i++) {
            double frequency = parseFrequency(bands[i]);
            double gain = parseGain(gains[i]);
            
            EqualizerBand band = new EqualizerBand(frequency, 1.0, gain);
            equalizer.getBands().add(band);
        }
    }

    private double parseFrequency(String freq) {
        freq = freq.toLowerCase();
        if (freq.endsWith("k")) {
            return Double.parseDouble(freq.replace("k", "")) * 1000;
        }
        return Double.parseDouble(freq);
    }

    private double parseGain(String gain) {
        return Double.parseDouble(gain.replace("+", ""));
    }

    private void setupAudioLayers() {
        // Configurar volúmenes iniciales
        double masterVolume = Double.parseDouble(audioConfig.getProperty("audio.master.volume"));
        double introVolume = Double.parseDouble(audioConfig.getProperty("intro.music.volume"));
        double finalVolume = masterVolume * introVolume;
        
        mainTrack.setVolume(0);
        percussionLayer.setVolume(0);
        synthLayer.setVolume(0);
        
        // Configurar efectos
        setupAudioEffects();
        
        // Sincronizar capas
        mainTrack.setOnPlaying(() -> {
            percussionLayer.seek(Duration.ZERO);
            synthLayer.seek(Duration.ZERO);
            percussionLayer.play();
            synthLayer.play();
        });
    }

    private void setupAudioEffects() {
        // Configurar reverb
        double reverbLevel = Double.parseDouble(audioConfig.getProperty("intro.music.reverb"));
        AudioEffect reverb = new AudioEffect() {
            @Override
            public void apply(float[] samples) {
                // Implementar reverb personalizado
                applyReverb(samples, reverbLevel);
            }
        };
        
        // Configurar stereo width
        int stereoWidth = Integer.parseInt(audioConfig.getProperty("intro.music.stereo.width"));
        AudioEffect stereoEnhancer = new AudioEffect() {
            @Override
            public void apply(float[] samples) {
                // Implementar expansión estéreo
                enhanceStereoWidth(samples, stereoWidth);
            }
        };
        
        // Aplicar efectos a las pistas
        mainTrack.getAudioEffects().add(reverb);
        mainTrack.getAudioEffects().add(stereoEnhancer);
    }

    private void applyReverb(float[] samples, double level) {
        // Implementación simplificada de reverb
        float[] buffer = new float[samples.length];
        System.arraycopy(samples, 0, buffer, 0, samples.length);
        
        for (int i = 0; i < samples.length; i++) {
            if (i > 1000) { // Delay básico
                samples[i] += buffer[i - 1000] * level;
            }
            samples[i] *= 0.9; // Evitar clipping
        }
    }

    private void enhanceStereoWidth(float[] samples, int width) {
        // Implementación de expansión estéreo
        for (int i = 0; i < samples.length; i += 2) {
            if (i + 1 < samples.length) {
                float left = samples[i];
                float right = samples[i + 1];
                float mid = (left + right) * 0.5f;
                float side = (left - right) * 0.5f;
                
                side *= (width / 100.0f);
                
                samples[i] = mid + side;
                samples[i + 1] = mid - side;
            }
        }
    }

    public CompletableFuture<Void> playIntro() {
        if (isPlaying) {
            return CompletableFuture.completedFuture(null);
        }
        
        CompletableFuture<Void> future = new CompletableFuture<>();
        isPlaying = true;
        
        // Configurar fade in
        int fadeInMs = Integer.parseInt(audioConfig.getProperty("intro.music.fade.in"));
        Timeline fadeIn = new Timeline(
            new KeyFrame(Duration.ZERO,
                new KeyValue(mainTrack.volumeProperty(), 0),
                new KeyValue(percussionLayer.volumeProperty(), 0),
                new KeyValue(synthLayer.volumeProperty(), 0)
            ),
            new KeyFrame(Duration.millis(fadeInMs),
                new KeyValue(mainTrack.volumeProperty(), 0.8),
                new KeyValue(percussionLayer.volumeProperty(), 0.7),
                new KeyValue(synthLayer.volumeProperty(), 0.6)
            )
        );
        
        // Configurar eventos de finalización
        mainTrack.setOnEndOfMedia(() -> {
            isPlaying = false;
            future.complete(null);
        });
        
        // Iniciar reproducción
        mainTrack.seek(Duration.ZERO);
        mainTrack.play();
        fadeIn.play();
        
        return future;
    }

    public void stopIntro() {
        if (!isPlaying) return;
        
        // Fade out suave
        Timeline fadeOut = new Timeline(
            new KeyFrame(Duration.ZERO,
                new KeyValue(mainTrack.volumeProperty(), mainTrack.getVolume()),
                new KeyValue(percussionLayer.volumeProperty(), percussionLayer.getVolume()),
                new KeyValue(synthLayer.volumeProperty(), synthLayer.getVolume())
            ),
            new KeyFrame(Duration.millis(1000),
                new KeyValue(mainTrack.volumeProperty(), 0),
                new KeyValue(percussionLayer.volumeProperty(), 0),
                new KeyValue(synthLayer.volumeProperty(), 0)
            )
        );
        
        fadeOut.setOnFinished(e -> {
            mainTrack.stop();
            percussionLayer.stop();
            synthLayer.stop();
            isPlaying = false;
        });
        
        fadeOut.play();
    }

    public void dispose() {
        stopIntro();
        mainTrack.dispose();
        percussionLayer.dispose();
        synthLayer.dispose();
    }
}