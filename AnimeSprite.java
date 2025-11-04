import javafx.scene.image.Image;
import javafx.util.Duration;
import javafx.animation.Animation;
import javafx.animation.Transition;
import javafx.scene.canvas.GraphicsContext;

public class AnimeSprite {
    // Sprite states
    public enum State {
        IDLE, ATTACK, SPECIAL_ATTACK, DAMAGED, DEATH
    }

    // Character types
    public enum CharacterType {
        // Heroes Legendarios
        COSMIC_WARRIOR("cosmic_warrior", 200, "Zen, el maestro de la energía cósmica", 5),
        WIND_NINJA("wind_ninja", 180, "Kaze, el ninja legendario del viento", 4),
        STORM_MASTER("storm_master", 190, "Storm, el guerrero de cuerpo cuántico", 5),
        CRYSTAL_TITAN("crystal_titan", 170, "Atlas, el gigante de cristal", 4),
        ELEMENT_SAGE("element_sage", 160, "Kirin, el maestro de los elementos", 4),

        // Military Units (Fuerzas modernas y futuras)
        SPEC_OPS("spec_ops", 100, "Soldado de Operaciones Especiales con equipo táctico avanzado", 2),
        HEAVY_GUNNER("gunner", 120, "Artillero pesado con armamento experimental", 3),
        STEALTH_SNIPER("sniper", 80, "Francotirador con camuflaje activo", 2),
        CYBER_SOLDIER("cyber", 140, "Soldado aumentado cibernéticamente", 3),
        MECH_WARRIOR("mech", 200, "Piloto de traje de combate mecanizado", 4),
        
        // Vehículos y Aeronaves
        STEALTH_FIGHTER("stealth", 160, "Caza furtivo de última generación", 4),
        ATTACK_CHOPPER("chopper", 150, "Helicóptero de ataque con misiles guiados", 3),
        HOVER_TANK("hover_tank", 180, "Tanque de levitación magnética", 4),
        COMBAT_DRONE("drone", 100, "Dron de combate con IA avanzada", 2),
        ORBITAL_STRIKER("orbital", 220, "Plataforma de ataque orbital", 5);

        private final String spriteKey;
        private final int health;
        private final String description;
        private final int powerLevel;

        CharacterType(String spriteKey, int health, String description, int powerLevel) {
            this.spriteKey = spriteKey;
            this.health = health;
            this.description = description;
            this.powerLevel = powerLevel;
        }
    }

    private final Image[] idleFrames;
    private final Image[] attackFrames;
    private final Image[] specialAttackFrames;
    private final Image[] damagedFrames;
    private final Image[] deathFrames;
    
    private State currentState = State.IDLE;
    private Animation currentAnimation;
    private double x, y;
    private final CharacterType type;
    
    public AnimeSprite(CharacterType type, double x, double y) {
        this.type = type;
        this.x = x;
        this.y = y;
        
        // Load sprite sheets for each animation state
        idleFrames = loadFrames(type.spriteKey + "_idle", 8);
        attackFrames = loadFrames(type.spriteKey + "_attack", 6);
        specialAttackFrames = loadFrames(type.spriteKey + "_special", 8);
        damagedFrames = loadFrames(type.spriteKey + "_damaged", 4);
        deathFrames = loadFrames(type.spriteKey + "_death", 6);
        
        initializeAnimations();
    }
    
    private Image[] loadFrames(String baseFileName, int frameCount) {
        Image[] frames = new Image[frameCount];
        for (int i = 0; i < frameCount; i++) {
            String fileName = String.format("/sprites/%s_%d.png", baseFileName, i);
            frames[i] = new Image(getClass().getResourceAsStream(fileName));
        }
        return frames;
    }
    
    private void initializeAnimations() {
        // Example for idle animation
        currentAnimation = new Transition() {
            {
                setCycleDuration(Duration.millis(800)); // Animation duration
                setCycleCount(Animation.INDEFINITE);
            }
            
            @Override
            protected void interpolate(double frac) {
                int frameIndex = Math.min((int) (frac * idleFrames.length), idleFrames.length - 1);
                // Frame update logic here
            }
        };
    }
    
    public void setState(State newState) {
        if (currentState != newState) {
            currentState = newState;
            updateAnimation();
        }
    }
    
    private void updateAnimation() {
        if (currentAnimation != null) {
            currentAnimation.stop();
        }
        
        switch (currentState) {
            case IDLE:
                playAnimation(idleFrames, 800);
                break;
            case ATTACK:
                playAnimation(attackFrames, 500);
                break;
            case SPECIAL_ATTACK:
                playAnimation(specialAttackFrames, 1000);
                break;
            case DAMAGED:
                playAnimation(damagedFrames, 400);
                break;
            case DEATH:
                playAnimation(deathFrames, 1000);
                break;
        }
    }
    
    private void playAnimation(Image[] frames, int duration) {
        currentAnimation = new Transition() {
            {
                setCycleDuration(Duration.millis(duration));
                setCycleCount(currentState == State.IDLE ? Animation.INDEFINITE : 1);
            }
            
            @Override
            protected void interpolate(double frac) {
                int frameIndex = Math.min((int) (frac * frames.length), frames.length - 1);
                // Frame update logic here
            }
        };
        currentAnimation.play();
    }
    
    public void draw(GraphicsContext gc) {
        // Draw the current frame based on the animation state
        Image currentFrame = getCurrentFrame();
        if (currentFrame != null) {
            gc.drawImage(currentFrame, x, y);
        }
    }
    
    private Image getCurrentFrame() {
        Image[] frames;
        switch (currentState) {
            case IDLE: frames = idleFrames; break;
            case ATTACK: frames = attackFrames; break;
            case SPECIAL_ATTACK: frames = specialAttackFrames; break;
            case DAMAGED: frames = damagedFrames; break;
            case DEATH: frames = deathFrames; break;
            default: return null;
        }
        
        double progress = ((Transition) currentAnimation).getCurrentTime().toMillis() / 
                         ((Transition) currentAnimation).getCycleDuration().toMillis();
        int frameIndex = Math.min((int) (progress * frames.length), frames.length - 1);
        return frames[frameIndex];
    }

    // Efectos visuales para ataques y habilidades especiales
    public static class VisualEffect {
        private final Image[] frames;
        private int currentFrame = 0;
        private final int duration;
        private double x, y;

        public VisualEffect(String effectName, int frameCount, int duration, double x, double y) {
            this.frames = new Image[frameCount];
            this.duration = duration;
            this.x = x;
            this.y = y;
            
            for (int i = 0; i < frameCount; i++) {
                String fileName = String.format("/effects/%s_%d.png", effectName, i);
                frames[i] = new Image(getClass().getResourceAsStream(fileName));
            }
        }

        public boolean update() {
            currentFrame++;
            return currentFrame < frames.length;
        }

        public void draw(GraphicsContext gc) {
            if (currentFrame < frames.length) {
                gc.drawImage(frames[currentFrame], x, y);
            }
        }
    }
}