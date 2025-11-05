package com.innovacab.game;

import javafx.scene.canvas.GraphicsContext;
import javafx.scene.paint.Color;
import javafx.scene.effect.BlendMode;
import java.util.ArrayList;
import java.util.List;
import java.util.Random;

/**
 * Sistema de partículas para efectos visuales
 */
public class ParticleSystem {
    private final List<Particle> particles;
    private final Random random;
    private ParticleEmitter emitter;
    private double time;
    
    public ParticleSystem() {
        this.particles = new ArrayList<>();
        this.random = new Random();
        this.time = 0;
    }
    
    public static class Particle {
        double x, y;
        double vx, vy;
        double life;
        double maxLife;
        double size;
        Color color;
        double rotation;
        double rotationSpeed;
        BlendMode blendMode;
        
        public Particle() {
            this.blendMode = BlendMode.ADD;
        }
    }
    
    public interface ParticleEmitter {
        void emit(ParticleSystem system, double x, double y, double time);
    }
    
    /**
     * Crea un emisor de partículas elementales
     */
    public static ParticleEmitter createElementalEmitter(String element) {
        return (system, x, y, time) -> {
            Color color;
            double size;
            int particleCount;
            
            switch (element.toLowerCase()) {
                case "fire":
                    color = Color.web("#FF4500");
                    size = 3 + Math.random() * 2;
                    particleCount = 5;
                    for (int i = 0; i < particleCount; i++) {
                        system.createFireParticle(x, y, color, size);
                    }
                    break;
                    
                case "water":
                    color = Color.web("#1E90FF");
                    size = 2 + Math.random() * 2;
                    particleCount = 8;
                    for (int i = 0; i < particleCount; i++) {
                        system.createWaterParticle(x, y, color, size);
                    }
                    break;
                    
                case "earth":
                    color = Color.web("#228B22");
                    size = 4 + Math.random() * 3;
                    particleCount = 3;
                    for (int i = 0; i < particleCount; i++) {
                        system.createEarthParticle(x, y, color, size);
                    }
                    break;
                    
                case "wind":
                    color = Color.web("#F0FFFF");
                    size = 2 + Math.random() * 1;
                    particleCount = 10;
                    for (int i = 0; i < particleCount; i++) {
                        system.createWindParticle(x, y, color, size);
                    }
                    break;
                    
                case "crystal":
                    color = Color.web("#B0E0E6");
                    size = 3 + Math.random() * 2;
                    particleCount = 4;
                    for (int i = 0; i < particleCount; i++) {
                        system.createCrystalParticle(x, y, color, size);
                    }
                    break;
                    
                case "lightning":
                    color = Color.web("#00FFFF");
                    size = 2 + Math.random() * 2;
                    particleCount = 6;
                    for (int i = 0; i < particleCount; i++) {
                        system.createLightningParticle(x, y, color, size);
                    }
                    break;
                    
                case "cosmic":
                    color = Color.web("#9370DB");
                    size = 2 + Math.random() * 3;
                    particleCount = 7;
                    for (int i = 0; i < particleCount; i++) {
                        system.createCosmicParticle(x, y, color, size);
                    }
                    break;
            }
        };
    }
    
    private void createFireParticle(double x, double y, Color baseColor, double size) {
        Particle p = new Particle();
        p.x = x;
        p.y = y;
        double angle = Math.random() * Math.PI * 2;
        double speed = 30 + Math.random() * 20;
        p.vx = Math.cos(angle) * speed;
        p.vy = Math.sin(angle) * speed - 50; // Tendencia a subir
        p.life = 0.5 + Math.random() * 0.5;
        p.maxLife = p.life;
        p.size = size;
        p.color = baseColor;
        p.rotation = Math.random() * 360;
        p.rotationSpeed = (Math.random() - 0.5) * 360;
        p.blendMode = BlendMode.ADD;
        particles.add(p);
    }
    
    private void createWaterParticle(double x, double y, Color baseColor, double size) {
        Particle p = new Particle();
        p.x = x;
        p.y = y;
        double angle = Math.random() * Math.PI * 2;
        double speed = 20 + Math.random() * 15;
        p.vx = Math.cos(angle) * speed;
        p.vy = Math.sin(angle) * speed;
        p.life = 1.0 + Math.random() * 0.5;
        p.maxLife = p.life;
        p.size = size;
        p.color = baseColor;
        p.blendMode = BlendMode.SRC_OVER;
        particles.add(p);
    }
    
    private void createEarthParticle(double x, double y, Color baseColor, double size) {
        Particle p = new Particle();
        p.x = x;
        p.y = y;
        double angle = Math.random() * Math.PI * 2;
        double speed = 10 + Math.random() * 10;
        p.vx = Math.cos(angle) * speed;
        p.vy = Math.sin(angle) * speed + 30; // Tendencia a caer
        p.life = 2.0 + Math.random();
        p.maxLife = p.life;
        p.size = size;
        p.color = baseColor;
        p.rotation = Math.random() * 360;
        p.rotationSpeed = (Math.random() - 0.5) * 180;
        p.blendMode = BlendMode.SRC_OVER;
        particles.add(p);
    }
    
    private void createWindParticle(double x, double y, Color baseColor, double size) {
        Particle p = new Particle();
        p.x = x;
        p.y = y;
        double angle = Math.random() * Math.PI * 2;
        double speed = 40 + Math.random() * 30;
        p.vx = Math.cos(angle) * speed;
        p.vy = Math.sin(angle) * speed;
        p.life = 0.3 + Math.random() * 0.3;
        p.maxLife = p.life;
        p.size = size;
        p.color = baseColor;
        p.blendMode = BlendMode.SCREEN;
        particles.add(p);
    }
    
    private void createCrystalParticle(double x, double y, Color baseColor, double size) {
        Particle p = new Particle();
        p.x = x;
        p.y = y;
        double angle = Math.random() * Math.PI * 2;
        double speed = 15 + Math.random() * 15;
        p.vx = Math.cos(angle) * speed;
        p.vy = Math.sin(angle) * speed;
        p.life = 1.5 + Math.random();
        p.maxLife = p.life;
        p.size = size;
        p.color = baseColor;
        p.rotation = Math.random() * 360;
        p.rotationSpeed = (Math.random() - 0.5) * 90;
        p.blendMode = BlendMode.ADD;
        particles.add(p);
    }
    
    private void createLightningParticle(double x, double y, Color baseColor, double size) {
        Particle p = new Particle();
        p.x = x;
        p.y = y;
        double angle = Math.random() * Math.PI * 2;
        double speed = 50 + Math.random() * 40;
        p.vx = Math.cos(angle) * speed;
        p.vy = Math.sin(angle) * speed;
        p.life = 0.2 + Math.random() * 0.2;
        p.maxLife = p.life;
        p.size = size;
        p.color = baseColor;
        p.blendMode = BlendMode.ADD;
        particles.add(p);
    }
    
    private void createCosmicParticle(double x, double y, Color baseColor, double size) {
        Particle p = new Particle();
        p.x = x;
        p.y = y;
        double angle = Math.random() * Math.PI * 2;
        double speed = 25 + Math.random() * 20;
        p.vx = Math.cos(angle) * speed;
        p.vy = Math.sin(angle) * speed;
        p.life = 1.0 + Math.random();
        p.maxLife = p.life;
        p.size = size;
        p.color = baseColor;
        p.rotation = Math.random() * 360;
        p.rotationSpeed = (Math.random() - 0.5) * 180;
        p.blendMode = BlendMode.SCREEN;
        particles.add(p);
    }
    
    public void setEmitter(ParticleEmitter emitter) {
        this.emitter = emitter;
    }
    
    public void update(double deltaTime, double emitterX, double emitterY) {
        time += deltaTime;
        
        // Emitir nuevas partículas
        if (emitter != null) {
            emitter.emit(this, emitterX, emitterY, time);
        }
        
        // Actualizar partículas existentes
        particles.removeIf(p -> {
            p.life -= deltaTime;
            if (p.life <= 0) return true;
            
            // Actualizar posición
            p.x += p.vx * deltaTime;
            p.y += p.vy * deltaTime;
            
            // Actualizar rotación
            p.rotation += p.rotationSpeed * deltaTime;
            
            return false;
        });
    }
    
    public void render(GraphicsContext gc) {
        for (Particle p : particles) {
            gc.save();
            
            // Configurar blend mode
            gc.setGlobalBlendMode(p.blendMode);
            
            // Calcular opacidad basada en vida
            double opacity = p.life / p.maxLife;
            Color particleColor = p.color.deriveColor(
                0, 1, 1, opacity
            );
            
            gc.setFill(particleColor);
            
            // Aplicar rotación si es necesario
            if (p.rotationSpeed != 0) {
                gc.translate(p.x, p.y);
                gc.rotate(p.rotation);
                gc.fillRect(-p.size/2, -p.size/2, p.size, p.size);
            } else {
                gc.fillOval(p.x - p.size/2, p.y - p.size/2, p.size, p.size);
            }
            
            gc.restore();
        }
    }
    
    public void clear() {
        particles.clear();
    }
    
    public int getParticleCount() {
        return particles.size();
    }

    public void createEffect(String effectType, float intensity) {
        ParticleEmitter emitter = createElementalEmitter(effectType);
        double centerX = 400; // Centro de la pantalla
        double centerY = 300;
        emitter.emit(this, centerX, centerY, time);
    }
}