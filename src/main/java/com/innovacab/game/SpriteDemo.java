package com.innovacab.game;

import javafx.application.Application;
import javafx.scene.Scene;
import javafx.scene.canvas.Canvas;
import javafx.scene.canvas.GraphicsContext;
import javafx.scene.layout.StackPane;
import javafx.stage.Stage;
import javafx.animation.AnimationTimer;
import com.innovacab.dialogue.DialogueBox;
import com.innovacab.dialogue.DialogueLoader;
import com.innovacab.game.ResourceManager;

public class SpriteDemo extends Application {
    private GraphicsContext gc;
    private ResourceManager resourceManager;
    private String currentCharacter = "cosmic_warrior";
    private String currentAnimation = "idle";
    private int currentFrame = 0;
    private long lastFrameTime = 0;
    private static final long FRAME_DURATION = 100_000_000L; // 100ms en nanosegundos

    private DialogueBox dialogueBox;
    private DialogueLoader dialogueLoader;
    
    @Override
    public void start(Stage stage) {
        resourceManager = ResourceManager.getInstance();
        dialogueLoader = DialogueLoader.getInstance();
        
        Canvas canvas = new Canvas(800, 600);
        gc = canvas.getGraphicsContext2D();
        
        // Crear caja de diálogo
        dialogueBox = new DialogueBox(400, 100);
        dialogueBox.setTranslateY(450); // Posicionar en la parte inferior
        
        // Crear layout
        StackPane gameArea = new StackPane(canvas, dialogueBox);
        Scene scene = new Scene(gameArea);
        
        stage.setScene(scene);
        stage.setTitle("Nova Clash - Sprite Demo");
        
        // Mostrar diálogo de introducción
        dialogueBox.showDialogue(dialogueLoader.getIntroDialogue(currentCharacter));
        
        // Animación principal
        AnimationTimer timer = new AnimationTimer() {
            @Override
            public void handle(long now) {
                if (now - lastFrameTime >= FRAME_DURATION) {
                    update();
                    render();
                    lastFrameTime = now;
                }
            }
        };
        
        timer.start();
        stage.show();
    }
    
    private void update() {
        // Actualizar el frame actual
        int maxFrames = resourceManager.getFrameCount(currentCharacter, currentAnimation);
        currentFrame = (currentFrame + 1) % maxFrames;
    }
    
    private void render() {
        // Limpiar el canvas
        gc.clearRect(0, 0, 800, 600);
        
        // Dibujar el sprite actual
        var sprite = resourceManager.loadSprite(currentCharacter, currentAnimation, currentFrame);
        if (sprite != null) {
            gc.drawImage(sprite, 350, 250);
        }
    }

    public static void main(String[] args) {
        launch(args);
    }
}