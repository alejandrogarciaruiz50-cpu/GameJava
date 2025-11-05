package com.innovacab.game;

import javafx.animation.AnimationTimer;
import javafx.scene.canvas.Canvas;
import javafx.scene.canvas.GraphicsContext;
import javafx.scene.paint.Color;
import javafx.scene.effect.GaussianBlur;
import javafx.scene.effect.Glow;
import com.innovacab.dialogue.DialogueBox;
import com.innovacab.dialogue.DialogueLoader;

/**
 * Maneja la secuencia de introducción del juego
 */
public class IntroSequence {
    private final Canvas canvas;
    private final GraphicsContext gc;
    private final ResourceManager resourceManager;
    private final DialogueLoader dialogueLoader;
    private final DialogueBox dialogueBox;
    private final TransitionManager transitionManager;
    private AnimationTimer animationTimer;
    private double progress;
    private boolean isComplete;
    private Runnable onCompleteCallback;
    
    // Estados de la intro
    private enum IntroState {
        FADE_IN,
        TITLE_APPEAR,
        CHARACTERS_INTRO,
        FINAL_FLOURISH,
        COMPLETE
    }
    
    private IntroState currentState;
    private double stateProgress;
    private final CharacterAnimation[] characters;
    private static final String[] CHARACTER_ORDER = {
        "cosmic_warrior",
        "wind_ninja",
        "storm_master",
        "crystal_titan",
        "element_sage"
    };
    
    public IntroSequence(Canvas canvas) {
        this.canvas = canvas;
        this.gc = canvas.getGraphicsContext2D();
        this.resourceManager = ResourceManager.getInstance();
        this.dialogueLoader = DialogueLoader.getInstance();
        this.dialogueBox = new DialogueBox(600, 100);
        this.transitionManager = new TransitionManager();
        this.progress = 0;
        this.isComplete = false;
        this.currentState = IntroState.FADE_IN;
        
        // Inicializar personajes
        characters = new CharacterAnimation[CHARACTER_ORDER.length];
        initializeCharacters();
    }
    
    private void initializeCharacters() {
        double centerX = canvas.getWidth() / 2;
        double centerY = canvas.getHeight() / 2;
        double radius = 200;
        
        for (int i = 0; i < CHARACTER_ORDER.length; i++) {
            double angle = Math.toRadians(360.0 / CHARACTER_ORDER.length * i - 90);
            double x = centerX + Math.cos(angle) * radius;
            double y = centerY + Math.sin(angle) * radius;
            
            // Cargar imagen del personaje
            var spriteSheet = resourceManager.loadSprite(CHARACTER_ORDER[i], "idle", 0);
            characters[i] = new CharacterAnimation(CHARACTER_ORDER[i], spriteSheet, 64, 64, 4, 16);
            characters[i].setX(x);
            characters[i].setY(y);
            characters[i].setScale(0.8);
        }
    }
    
    public void start() {
        if (animationTimer != null) {
            return;
        }
        
        animationTimer = new AnimationTimer() {
            private long lastUpdate = 0;
            
            @Override
            public void handle(long now) {
                if (lastUpdate == 0) {
                    lastUpdate = now;
                    return;
                }
                
                double deltaTime = (now - lastUpdate) / 1_000_000_000.0;
                update(deltaTime);
                render();
                
                lastUpdate = now;
            }
        };
        
        animationTimer.start();
    }
    
    private void update(double deltaTime) {
        if (isComplete) return;
        
        stateProgress += deltaTime * getStateSpeed();
        
        if (stateProgress >= 1.0) {
            advanceState();
        }
        
        updateCurrentState(deltaTime);
    }
    
    private double getStateSpeed() {
        switch (currentState) {
            case FADE_IN: return 0.5;
            case TITLE_APPEAR: return 0.3;
            case CHARACTERS_INTRO: return 0.2;
            case FINAL_FLOURISH: return 0.4;
            default: return 1.0;
        }
    }
    
    private void advanceState() {
        stateProgress = 0;
        
        switch (currentState) {
            case FADE_IN:
                currentState = IntroState.TITLE_APPEAR;
                break;
            case TITLE_APPEAR:
                currentState = IntroState.CHARACTERS_INTRO;
                break;
            case CHARACTERS_INTRO:
                currentState = IntroState.FINAL_FLOURISH;
                break;
            case FINAL_FLOURISH:
                currentState = IntroState.COMPLETE;
                complete();
                break;
            case COMPLETE:
                break;
        }
    }
    
    private void updateCurrentState(double deltaTime) {
        switch (currentState) {
            case FADE_IN:
                updateFadeIn();
                break;
            case TITLE_APPEAR:
                updateTitleAppear();
                break;
            case CHARACTERS_INTRO:
                updateCharactersIntro(deltaTime);
                break;
            case FINAL_FLOURISH:
                updateFinalFlourish(deltaTime);
                break;
        }
    }
    
    private void updateFadeIn() {
        progress = stateProgress;
    }
    
    private void updateTitleAppear() {
        progress = Math.min(1.0, stateProgress * 2);
    }
    
    private void updateCharactersIntro(double deltaTime) {
        int activeCharacter = (int)(stateProgress * characters.length);
        
        for (int i = 0; i < characters.length; i++) {
            if (i <= activeCharacter) {
                characters[i].setScale(0.8 + Math.sin(stateProgress * Math.PI * 2) * 0.1);
                
                if (i == activeCharacter) {
                    // Mostrar diálogo del personaje actual
                    dialogueBox.showDialogue(
                        dialogueLoader.getIntroDialogue(CHARACTER_ORDER[i])
                    );
                }
            }
        }
    }
    
    private void updateFinalFlourish(double deltaTime) {
        for (CharacterAnimation character : characters) {
            character.setScale(0.8 + Math.sin(stateProgress * Math.PI) * 0.2);
        }
    }
    
    private void render() {
        gc.clearRect(0, 0, canvas.getWidth(), canvas.getHeight());
        
        // Fondo
        renderBackground();
        
        // Título
        if (currentState.ordinal() >= IntroState.TITLE_APPEAR.ordinal()) {
            renderTitle();
        }
        
        // Personajes
        if (currentState.ordinal() >= IntroState.CHARACTERS_INTRO.ordinal()) {
            renderCharacters();
        }
        
        // Efectos finales
        if (currentState == IntroState.FINAL_FLOURISH) {
            renderFinalEffects();
        }
    }
    
    private void renderBackground() {
        gc.setFill(Color.BLACK);
        gc.fillRect(0, 0, canvas.getWidth(), canvas.getHeight());
        
        // Efecto de estrellas
        int numStars = 100;
        for (int i = 0; i < numStars; i++) {
            double x = Math.random() * canvas.getWidth();
            double y = Math.random() * canvas.getHeight();
            double size = 1 + Math.random() * 2;
            
            gc.setFill(Color.WHITE.deriveColor(
                0, 1, 1, 
                0.5 + Math.sin(progress * Math.PI + i) * 0.5
            ));
            
            gc.fillOval(x, y, size, size);
        }
    }
    
    private void renderTitle() {
        String title = "¡MANGA DEFENSE!";
        gc.setFont(javafx.scene.text.Font.font("Arial", 48));
        
        // Efecto de brillo
        gc.setEffect(new Glow(0.8));
        gc.setFill(Color.WHITE);
        
        double titleWidth = gc.getFont().getSize() * title.length() * 0.6;
        double x = (canvas.getWidth() - titleWidth) / 2;
        double y = 100;
        
        gc.fillText(title, x, y);
        gc.setEffect(null);
    }
    
    private void renderCharacters() {
        for (CharacterAnimation character : characters) {
            character.render(gc);
        }
    }
    
    private void renderFinalEffects() {
        // Efecto de resplandor final
        gc.setGlobalAlpha(Math.sin(stateProgress * Math.PI) * 0.5);
        gc.setEffect(new GaussianBlur(20));
        
        for (CharacterAnimation character : characters) {
            double x = character.getX();
            double y = character.getY();
            double size = 100;
            
            gc.setFill(Color.WHITE);
            gc.fillOval(x - size/2, y - size/2, size, size);
        }
        
        gc.setGlobalAlpha(1.0);
        gc.setEffect(null);
    }
    
    private void complete() {
        isComplete = true;
        if (animationTimer != null) {
            animationTimer.stop();
        }
        
        if (onCompleteCallback != null) {
            onCompleteCallback.run();
        }
    }
    
    public void setOnComplete(Runnable callback) {
        this.onCompleteCallback = callback;
    }
    
    public boolean isComplete() {
        return isComplete;
    }
    
    public void skip() {
        complete();
    }
}