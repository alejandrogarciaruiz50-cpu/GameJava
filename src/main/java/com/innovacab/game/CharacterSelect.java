package com.innovacab.game;

import javafx.animation.KeyFrame;
import javafx.animation.Timeline;
import javafx.scene.canvas.Canvas;
import javafx.scene.canvas.GraphicsContext;
import javafx.scene.layout.StackPane;
import javafx.scene.paint.Color;
import javafx.util.Duration;
import javafx.scene.input.MouseEvent;
import javafx.scene.effect.DropShadow;
import javafx.scene.effect.Glow;
import com.innovacab.dialogue.DialogueBox;
import com.innovacab.dialogue.DialogueLoader;

/**
 * Pantalla de selección de personajes con animaciones interactivas
 */
public class CharacterSelect extends StackPane {
    private final Canvas canvas;
    private final GraphicsContext gc;
    private final ResourceManager resourceManager;
    private final DialogueLoader dialogueLoader;
    private final DialogueBox dialogueBox;
    
    // Personajes disponibles
    private final String[] characters = {
        "cosmic_warrior",
        "wind_ninja",
        "storm_master",
        "crystal_titan",
        "element_sage"
    };
    
    // Estado de la animación para cada personaje
    private static class CharacterState {
        String currentAnim = "idle";
        int currentFrame = 0;
        boolean isHovered = false;
        int x, y; // Posición en pantalla
        double scale = 1.0;
        boolean isSelected = false;
    }
    
    private final CharacterState[] characterStates;
    private String selectedCharacter = null;
    private Timeline animationTimeline;
    
    public CharacterSelect() {
        // Inicializar componentes
        canvas = new Canvas(1200, 700);
        gc = canvas.getGraphicsContext2D();
        resourceManager = ResourceManager.getInstance();
        dialogueLoader = DialogueLoader.getInstance();
        dialogueBox = new DialogueBox(400, 100);
        dialogueBox.setTranslateY(550);
        
        characterStates = new CharacterState[characters.length];
        initializeCharacterStates();
        
        // Configurar el layout
        getChildren().addAll(canvas, dialogueBox);
        
        // Configurar eventos del mouse
        setupMouseEvents();
        
        // Iniciar animación
        startAnimation();
    }
    
    private void initializeCharacterStates() {
        int spacing = 200;
        int startX = 200;
        int y = 300;
        
        for (int i = 0; i < characters.length; i++) {
            characterStates[i] = new CharacterState();
            characterStates[i].x = startX + (i * spacing);
            characterStates[i].y = y;
        }
    }
    
    private void setupMouseEvents() {
        canvas.setOnMouseMoved(this::handleMouseMove);
        canvas.setOnMouseClicked(this::handleMouseClick);
    }
    
    private void handleMouseMove(MouseEvent event) {
        double mouseX = event.getX();
        double mouseY = event.getY();
        
        for (int i = 0; i < characters.length; i++) {
            CharacterState state = characterStates[i];
            boolean wasHovered = state.isHovered;
            
            // Verificar si el mouse está sobre el personaje
            int size = resourceManager.getSpriteSize(characters[i]);
            state.isHovered = mouseX >= state.x - (size/2) && 
                            mouseX <= state.x + (size/2) &&
                            mouseY >= state.y - size &&
                            mouseY <= state.y;
            
            // Si cambió el estado de hover
            if (wasHovered != state.isHovered) {
                if (state.isHovered) {
                    // Mostrar diálogo y hacer animación de hover
                    dialogueBox.showDialogue(dialogueLoader.getIntroDialogue(characters[i]));
                    state.currentAnim = "idle";
                    state.scale = 1.2;
                } else {
                    state.scale = 1.0;
                }
            }
        }
    }
    
    private void handleMouseClick(MouseEvent event) {
        double mouseX = event.getX();
        double mouseY = event.getY();
        
        for (int i = 0; i < characters.length; i++) {
            CharacterState state = characterStates[i];
            int size = resourceManager.getSpriteSize(characters[i]);
            
            if (mouseX >= state.x - (size/2) && 
                mouseX <= state.x + (size/2) &&
                mouseY >= state.y - size &&
                mouseY <= state.y) {
                
                // Seleccionar/deseleccionar personaje
                if (!state.isSelected) {
                    // Deseleccionar el personaje anterior
                    for (CharacterState cs : characterStates) {
                        cs.isSelected = false;
                    }
                    
                    // Seleccionar el nuevo personaje
                    state.isSelected = true;
                    selectedCharacter = characters[i];
                    state.currentAnim = "special";
                    dialogueBox.showDialogue(dialogueLoader.getRandomDialogue(characters[i]));
                }
            }
        }
    }
    
    private void startAnimation() {
        animationTimeline = new Timeline(
            new KeyFrame(Duration.millis(100), e -> updateAnimation())
        );
        animationTimeline.setCycleCount(Timeline.INDEFINITE);
        animationTimeline.play();
    }
    
    private void updateAnimation() {
        // Limpiar canvas
        gc.clearRect(0, 0, canvas.getWidth(), canvas.getHeight());
        
        // Dibujar título
        gc.setFill(Color.WHITE);
        gc.setStroke(Color.GOLD);
        gc.setLineWidth(2);
        gc.setFont(javafx.scene.text.Font.font("Arial", 48));
        String title = "¡Selecciona tu Personaje!";
        gc.strokeText(title, (canvas.getWidth() - gc.getFont().getSize() * title.length() * 0.5) / 2, 100);
        gc.fillText(title, (canvas.getWidth() - gc.getFont().getSize() * title.length() * 0.5) / 2, 100);
        
        // Dibujar cada personaje
        for (int i = 0; i < characters.length; i++) {
            CharacterState state = characterStates[i];
            
            // Actualizar frame de animación
            state.currentFrame = (state.currentFrame + 1) % 
                resourceManager.getFrameCount(characters[i], state.currentAnim);
            
            // Cargar sprite
            var sprite = resourceManager.loadSprite(characters[i], state.currentAnim, state.currentFrame);
            if (sprite != null) {
                // Aplicar efectos visuales
                gc.save();
                
                // Traducir al centro del personaje
                gc.translate(state.x, state.y);
                
                // Aplicar escala
                gc.scale(state.scale, state.scale);
                
                // Efectos de selección/hover
                if (state.isSelected) {
                    gc.setEffect(new Glow(0.5));
                } else if (state.isHovered) {
                    gc.setEffect(new DropShadow(20, Color.GOLD));
                }
                
                // Dibujar sprite centrado
                gc.drawImage(sprite, 
                    -sprite.getWidth() / 2,
                    -sprite.getHeight());
                
                gc.restore();
            }
        }
    }
    
    public String getSelectedCharacter() {
        return selectedCharacter;
    }
    
    public void stopAnimation() {
        if (animationTimeline != null) {
            animationTimeline.stop();
        }
    }
}