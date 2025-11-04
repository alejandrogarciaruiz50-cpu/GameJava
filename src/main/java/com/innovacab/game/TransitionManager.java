package com.innovacab.game;

import javafx.animation.Interpolator;
import javafx.animation.KeyFrame;
import javafx.animation.KeyValue;
import javafx.animation.Timeline;
import javafx.scene.canvas.GraphicsContext;
import javafx.scene.effect.BlendMode;
import javafx.scene.effect.GaussianBlur;
import javafx.util.Duration;

/**
 * Maneja las transiciones visuales entre estados de los personajes
 */
public class TransitionManager {
    private final ResourceManager resourceManager;
    private Timeline currentTransition;
    private double transitionProgress;
    private String fromState;
    private String toState;
    
    public TransitionManager() {
        this.resourceManager = ResourceManager.getInstance();
        this.transitionProgress = 0;
    }
    
    /**
     * Inicia una transición entre dos estados
     */
    public void startTransition(String fromState, String toState, double duration, Runnable onComplete) {
        if (currentTransition != null) {
            currentTransition.stop();
        }
        
        this.fromState = fromState;
        this.toState = toState;
        this.transitionProgress = 0;
        
        currentTransition = new Timeline(
            new KeyFrame(Duration.ZERO, 
                new KeyValue(this::setProgress, 0, Interpolator.EASE_BOTH)),
            new KeyFrame(Duration.seconds(duration), 
                new KeyValue(this::setProgress, 1, Interpolator.EASE_BOTH))
        );
        
        currentTransition.setOnFinished(event -> {
            if (onComplete != null) {
                onComplete.run();
            }
        });
        
        currentTransition.play();
    }
    
    private void setProgress(double progress) {
        this.transitionProgress = progress;
    }
    
    /**
     * Renderiza la transición actual
     */
    public void render(GraphicsContext gc, CharacterAnimation character) {
        if (currentTransition == null || fromState == null || toState == null) {
            return;
        }
        
        // Guardar estado del contexto gráfico
        gc.save();
        
        // Configurar modo de mezcla para la transición
        gc.setGlobalBlendMode(BlendMode.SRC_OVER);
        
        // Obtener imágenes de los estados
        var fromSprite = resourceManager.loadSprite(
            character.getCharacterName(), fromState, 0);
        var toSprite = resourceManager.loadSprite(
            character.getCharacterName(), toState, 0);
        
        if (fromSprite != null && toSprite != null) {
            double x = character.getX();
            double y = character.getY();
            double scale = character.getScale();
            
            // Dibujar estado inicial con opacidad decreciente
            gc.setGlobalAlpha(1 - transitionProgress);
            gc.drawImage(fromSprite, 
                x - fromSprite.getWidth() * scale / 2,
                y - fromSprite.getHeight() * scale / 2,
                fromSprite.getWidth() * scale,
                fromSprite.getHeight() * scale);
            
            // Dibujar estado final con opacidad creciente
            gc.setGlobalAlpha(transitionProgress);
            gc.drawImage(toSprite,
                x - toSprite.getWidth() * scale / 2,
                y - toSprite.getHeight() * scale / 2,
                toSprite.getWidth() * scale,
                toSprite.getHeight() * scale);
            
            // Añadir efectos de transición
            applyTransitionEffects(gc, x, y, scale);
        }
        
        // Restaurar estado del contexto gráfico
        gc.restore();
    }
    
    private void applyTransitionEffects(GraphicsContext gc, double x, double y, double scale) {
        // Efecto de desenfoque durante la transición
        gc.setEffect(new GaussianBlur(10 * transitionProgress));
        
        // Efecto de brillo
        gc.setGlobalBlendMode(BlendMode.ADD);
        gc.setGlobalAlpha(0.5 * Math.sin(transitionProgress * Math.PI));
        
        // Dibujar partículas de transición
        drawTransitionParticles(gc, x, y, scale);
    }
    
    private void drawTransitionParticles(GraphicsContext gc, double x, double y, double scale) {
        int particleCount = 20;
        double radius = 50 * scale;
        
        for (int i = 0; i < particleCount; i++) {
            double angle = (360.0 / particleCount * i) + (transitionProgress * 360);
            double distance = radius * (1 - transitionProgress);
            
            double particleX = x + Math.cos(Math.toRadians(angle)) * distance;
            double particleY = y + Math.sin(Math.toRadians(angle)) * distance;
            
            double particleSize = 5 * scale * (1 - transitionProgress);
            
            gc.fillOval(
                particleX - particleSize/2,
                particleY - particleSize/2,
                particleSize,
                particleSize
            );
        }
    }
    
    /**
     * Verifica si hay una transición en progreso
     */
    public boolean isTransitioning() {
        return currentTransition != null && 
               currentTransition.getStatus() == javafx.animation.Animation.Status.RUNNING;
    }
    
    /**
     * Detiene la transición actual
     */
    public void stopTransition() {
        if (currentTransition != null) {
            currentTransition.stop();
            currentTransition = null;
        }
    }
    
    /**
     * Obtiene el progreso actual de la transición
     */
    public double getProgress() {
        return transitionProgress;
    }
    
    /**
     * Obtiene el estado inicial de la transición
     */
    public String getFromState() {
        return fromState;
    }
    
    /**
     * Obtiene el estado final de la transición
     */
    public String getToState() {
        return toState;
    }
}