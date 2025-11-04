import javafx.scene.*;
import javafx.scene.paint.PhongMaterial;
import javafx.scene.shape.*;
import javafx.scene.paint.Color;
import javafx.scene.effect.Bloom;
import javafx.scene.effect.Glow;
import javafx.animation.*;
import javafx.util.Duration;
import java.util.ArrayList;
import java.util.List;
import java.util.Random;

public class EnergyEffectSystem {
    private final Group effectsRoot;
    private final List<ParticleEmitter> emitters;
    private final Random random;

    public EnergyEffectSystem() {
        this.effectsRoot = new Group();
        this.emitters = new ArrayList<>();
        this.random = new Random();
        setupDefaultEffects();
    }

    private void setupDefaultEffects() {
        // Efecto de aura base
        createEnergyAura();
        // Sistema de partículas orbital
        createOrbitalParticles();
        // Líneas de energía pulsantes
        createEnergyLines();
    }

    private void createEnergyAura() {
        Sphere aura = new Sphere(50);
        PhongMaterial auraMaterial = new PhongMaterial();
        auraMaterial.setDiffuseColor(Color.TRANSPARENT);
        auraMaterial.setSpecularColor(Color.CYAN);
        aura.setMaterial(auraMaterial);
        aura.setOpacity(0.3);
        
        Bloom bloom = new Bloom(0.8);
        Glow glow = new Glow(0.8);
        aura.setEffect(bloom);
        
        // Animación de pulso
        ScaleTransition pulse = new ScaleTransition(Duration.seconds(2), aura);
        pulse.setFromX(1.0);
        pulse.setFromY(1.0);
        pulse.setFromZ(1.0);
        pulse.setToX(1.2);
        pulse.setToY(1.2);
        pulse.setToZ(1.2);
        pulse.setCycleCount(Animation.INDEFINITE);
        pulse.setAutoReverse(true);
        pulse.play();
        
        effectsRoot.getChildren().add(aura);
    }

    private void createOrbitalParticles() {
        for (int i = 0; i < 3; i++) {
            ParticleEmitter emitter = new ParticleEmitter(
                Color.CYAN, 
                10, // Número de partículas
                20  // Tamaño de la órbita
            );
            emitters.add(emitter);
            effectsRoot.getChildren().add(emitter.getRoot());
        }
    }

    private void createEnergyLines() {
        for (int i = 0; i < 8; i++) {
            double angle = i * 45;
            createEnergyLine(angle);
        }
    }

    private void createEnergyLine(double angle) {
        Box line = new Box(2, 30, 2);
        PhongMaterial material = new PhongMaterial();
        material.setDiffuseColor(Color.BLUE);
        material.setSpecularColor(Color.CYAN);
        line.setMaterial(material);
        
        // Efectos visuales
        Bloom bloom = new Bloom(0.7);
        line.setEffect(bloom);
        
        // Posicionamiento
        line.getTransforms().add(new javafx.scene.transform.Rotate(angle, Rotate.Y_AXIS));
        line.setTranslateY(-15);
        
        // Animación de brillo pulsante
        Timeline pulse = new Timeline(
            new KeyFrame(Duration.ZERO, 
                new KeyValue(material.diffuseColorProperty(), Color.BLUE)
            ),
            new KeyFrame(Duration.seconds(1),
                new KeyValue(material.diffuseColorProperty(), Color.CYAN)
            )
        );
        pulse.setCycleCount(Animation.INDEFINITE);
        pulse.setAutoReverse(true);
        pulse.play();
        
        effectsRoot.getChildren().add(line);
    }

    public void update() {
        emitters.forEach(ParticleEmitter::update);
    }

    public Group getRoot() {
        return effectsRoot;
    }

    // Clase interna para el sistema de partículas
    private class ParticleEmitter {
        private final Group particleRoot;
        private final List<Particle> particles;
        private final Color color;
        private final double orbitRadius;
        
        public ParticleEmitter(Color color, int particleCount, double orbitRadius) {
            this.particleRoot = new Group();
            this.particles = new ArrayList<>();
            this.color = color;
            this.orbitRadius = orbitRadius;
            
            for (int i = 0; i < particleCount; i++) {
                createParticle();
            }
        }
        
        private void createParticle() {
            Sphere particle = new Sphere(1.5);
            PhongMaterial material = new PhongMaterial(color);
            particle.setMaterial(material);
            
            // Efectos visuales
            Bloom bloom = new Bloom(0.7);
            Glow glow = new Glow(0.5);
            particle.setEffect(bloom);
            
            // Posición inicial aleatoria
            double angle = random.nextDouble() * 360;
            double height = random.nextDouble() * 40 - 20;
            
            Particle p = new Particle(particle, angle, height);
            particles.add(p);
            particleRoot.getChildren().add(particle);
        }
        
        public void update() {
            particles.forEach(p -> {
                p.angle += 2;
                if (p.angle >= 360) p.angle = 0;
                
                double x = Math.cos(Math.toRadians(p.angle)) * orbitRadius;
                double z = Math.sin(Math.toRadians(p.angle)) * orbitRadius;
                
                p.sphere.setTranslateX(x);
                p.sphere.setTranslateY(p.height);
                p.sphere.setTranslateZ(z);
            });
        }
        
        public Group getRoot() {
            return particleRoot;
        }
    }
    
    private static class Particle {
        private final Sphere sphere;
        private double angle;
        private final double height;
        
        public Particle(Sphere sphere, double angle, double height) {
            this.sphere = sphere;
            this.angle = angle;
            this.height = height;
        }
    }

    // Efectos especiales para habilidades
    public void triggerSpecialAttack() {
        // Onda expansiva de energía
        Sphere wave = new Sphere(5);
        PhongMaterial waveMaterial = new PhongMaterial();
        waveMaterial.setDiffuseColor(Color.CYAN);
        wave.setMaterial(waveMaterial);
        wave.setOpacity(0.4);
        
        ScaleTransition expansion = new ScaleTransition(Duration.seconds(1), wave);
        expansion.setToX(20);
        expansion.setToY(20);
        expansion.setToZ(20);
        expansion.setOnFinished(e -> effectsRoot.getChildren().remove(wave));
        
        effectsRoot.getChildren().add(wave);
        expansion.play();
    }
}