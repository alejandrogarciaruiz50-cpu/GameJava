import javafx.scene.*;
import javafx.scene.paint.PhongMaterial;
import javafx.scene.shape.Box;
import javafx.scene.shape.Cylinder;
import javafx.scene.shape.Sphere;
import javafx.scene.paint.Color;
import javafx.scene.transform.Rotate;
import javafx.animation.*;
import javafx.util.Duration;

public class AnimeSprite3D {
    private final Group model;
    private final ParallelTransition currentAnimation;
    private final CharacterType characterType;
    private final EnergyEffectSystem effectSystem;
    private final Group fullModel; // Contenedor para modelo y efectos
    
    public static enum CharacterState {
        IDLE, ATTACK, SPECIAL_ATTACK
    }

    public AnimeSprite3D(CharacterType type) {
        this.characterType = type;
        this.effectSystem = new EnergyEffectSystem();
        this.model = createCharacterModel();
        this.currentAnimation = new ParallelTransition();
        this.fullModel = new Group();
        this.fullModel.getChildren().addAll(model, effectSystem.getRoot());
        setupDefaultAnimations();
    }

    private Group createCharacterModel() {
        Group character = new Group();
        
        switch (characterType) {
            case COSMIC_WARRIOR:
                createCosmicWarriorModel(character);
                break;
            case WIND_NINJA:
                createWindNinjaModel(character);
                break;
            // ... otros casos
        }
        
        return character;
    }

    private void createCosmicWarriorModel(Group character) {
        // Cuerpo principal futurista
        Box torso = new Box(30, 40, 20);
        PhongMaterial torsoMaterial = new PhongMaterial();
        torsoMaterial.setDiffuseColor(Color.SILVER);
        torsoMaterial.setSpecularColor(Color.LIGHTBLUE);
        torso.setMaterial(torsoMaterial);

        // Cabeza con visor holográfico
        Sphere head = new Sphere(15);
        PhongMaterial headMaterial = new PhongMaterial();
        headMaterial.setDiffuseColor(Color.DARKBLUE);
        headMaterial.setSpecularColor(Color.AQUA);
        head.setMaterial(headMaterial);
        head.setTranslateY(-30);

        // Hombreras energéticas
        Cylinder leftShoulder = new Cylinder(12, 15);
        Cylinder rightShoulder = new Cylinder(12, 15);
        PhongMaterial shoulderMaterial = new PhongMaterial();
        shoulderMaterial.setDiffuseColor(Color.BLUE);
        shoulderMaterial.setSpecularColor(Color.CYAN);
        leftShoulder.setMaterial(shoulderMaterial);
        rightShoulder.setMaterial(shoulderMaterial);
        leftShoulder.setTranslateX(-25);
        leftShoulder.setTranslateY(-15);
        rightShoulder.setTranslateX(25);
        rightShoulder.setTranslateY(-15);

        // Núcleo de energía
        Sphere core = new Sphere(10);
        PhongMaterial coreMaterial = new PhongMaterial();
        coreMaterial.setDiffuseColor(Color.CYAN);
        coreMaterial.setSpecularColor(Color.WHITE);
        core.setMaterial(coreMaterial);

        // Añadir efectos de energía
        for (int i = 0; i < 8; i++) {
            double angle = i * 45;
            Box energyLine = new Box(5, 20, 5);
            PhongMaterial energyMaterial = new PhongMaterial();
            energyMaterial.setDiffuseColor(Color.CYAN);
            energyLine.setMaterial(energyMaterial);
            energyLine.getTransforms().add(new Rotate(angle, Rotate.Y_AXIS));
            energyLine.setTranslateY(-10);
            character.getChildren().add(energyLine);
        }

        character.getChildren().addAll(torso, head, leftShoulder, rightShoulder, core);
    }

    private void setupDefaultAnimations() {
        // Rotación constante del núcleo de energía
        RotateTransition coreRotation = new RotateTransition(Duration.seconds(2));
        coreRotation.setAxis(Rotate.Y_AXIS);
        coreRotation.setByAngle(360);
        coreRotation.setCycleCount(Animation.INDEFINITE);
        coreRotation.setInterpolator(Interpolator.LINEAR);
        
        // Pulso de energía
        ScaleTransition energyPulse = new ScaleTransition(Duration.seconds(1));
        energyPulse.setFromX(1.0);
        energyPulse.setFromY(1.0);
        energyPulse.setToX(1.2);
        energyPulse.setToY(1.2);
        energyPulse.setCycleCount(Animation.INDEFINITE);
        energyPulse.setAutoReverse(true);
        
        currentAnimation.getChildren().addAll(coreRotation, energyPulse);
    }

    public void playAnimation(CharacterState state) {
        currentAnimation.stop();
        
        switch (state) {
            case IDLE:
                playIdleAnimation();
                break;
            case ATTACK:
                playAttackAnimation();
                break;
            case SPECIAL_ATTACK:
                playSpecialAttackAnimation();
                break;
        }
    }

    private void playIdleAnimation() {
        // Animación suave de flotación
        TranslateTransition hover = new TranslateTransition(Duration.seconds(2));
        hover.setByY(10);
        hover.setCycleCount(Animation.INDEFINITE);
        hover.setAutoReverse(true);
        
        currentAnimation.getChildren().add(hover);
        currentAnimation.play();
    }

    private void playAttackAnimation() {
        // Sistema de sonido
        SoundSystem soundSystem = SoundSystem.getInstance();
        
        // Secuencia de ataque rápido
        SequentialTransition attack = new SequentialTransition();
        
        // Preparación con sonido
        RotateTransition prepare = new RotateTransition(Duration.millis(200));
        prepare.setByAngle(-45);
        prepare.setOnFinished(e -> soundSystem.playEffect(SoundSystem.SoundEffect.POWER_UP));
        
        // Golpe con impacto sonoro
        RotateTransition strike = new RotateTransition(Duration.millis(100));
        strike.setByAngle(90);
        strike.setOnFinished(e -> {
            soundSystem.playEffect(SoundSystem.SoundEffect.ENERGY_BLAST);
            soundSystem.playEffect(SoundSystem.SoundEffect.IMPACT_HEAVY);
        });
        
        // Retorno con efecto de sonido
        RotateTransition returnMove = new RotateTransition(Duration.millis(300));
        returnMove.setByAngle(-45);
        returnMove.setOnFinished(e -> soundSystem.playEffect(SoundSystem.SoundEffect.TELEPORT));
        
        attack.getChildren().addAll(prepare, strike, returnMove);
        currentAnimation.getChildren().add(attack);
        
        // Iniciar música de batalla si no está reproduciéndose
        soundSystem.playBattleMusic(SoundSystem.MusicType.BATTLE_ROCK);
        
        currentAnimation.play();
    }

    private void playSpecialAttackAnimation() {
        // Efecto de poder especial
        ParallelTransition special = new ParallelTransition();
        
        // Rotación energética mejorada
        RotateTransition energySpin = new RotateTransition(Duration.seconds(1.5));
        energySpin.setAxis(Rotate.Y_AXIS);
        energySpin.setByAngle(1080); // 3 rotaciones completas
        
        // Pulso de energía más dramático
        ScaleTransition powerUp = new ScaleTransition(Duration.seconds(1.5));
        powerUp.setToX(2.5);
        powerUp.setToY(2.5);
        powerUp.setToZ(2.5);
        powerUp.setAutoReverse(true);
        
        // Efectos de energía adicionales
        effectSystem.triggerSpecialAttack();
        
        // Levitación durante el ataque
        TranslateTransition levitate = new TranslateTransition(Duration.seconds(1.5));
        levitate.setByY(-50);
        levitate.setAutoReverse(true);
        
        // Añadir todos los efectos
        special.getChildren().addAll(energySpin, powerUp, levitate);
        
        // Secuencia completa
        SequentialTransition sequence = new SequentialTransition();
        sequence.getChildren().addAll(
            special,
            new PauseTransition(Duration.seconds(0.5))
        );
        
        // Callback al finalizar la animación
        sequence.setOnFinished(e -> {
            effectSystem.update();
            currentAnimation.play();
        });
        
        currentAnimation.getChildren().add(sequence);
        currentAnimation.play();
    }

    public Group getModel() {
        return model;
    }

    public void setPosition(double x, double y, double z) {
        model.setTranslateX(x);
        model.setTranslateY(y);
        model.setTranslateZ(z);
    }

    public void setRotation(double angle) {
        model.setRotate(angle);
    }
}