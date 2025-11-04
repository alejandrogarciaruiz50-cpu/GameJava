package com.innovacab.dialogue;

import javafx.animation.FadeTransition;
import javafx.scene.control.Label;
import javafx.scene.layout.StackPane;
import javafx.scene.paint.Color;
import javafx.scene.shape.Rectangle;
import javafx.scene.text.Font;
import javafx.scene.text.TextAlignment;
import javafx.util.Duration;

/**
 * Componente visual para mostrar diálogos en el juego
 */
public class DialogueBox extends StackPane {
    private final Rectangle background;
    private final Label dialogueLabel;
    private final FadeTransition fadeIn;
    private final FadeTransition fadeOut;
    
    public DialogueBox(double width, double height) {
        // Crear el fondo semi-transparente
        background = new Rectangle(width, height);
        background.setFill(Color.rgb(0, 0, 0, 0.7));
        background.setArcWidth(20);
        background.setArcHeight(20);
        
        // Configurar el texto
        dialogueLabel = new Label();
        dialogueLabel.setFont(Font.font("Arial", 18));
        dialogueLabel.setTextFill(Color.WHITE);
        dialogueLabel.setWrapText(true);
        dialogueLabel.setTextAlignment(TextAlignment.CENTER);
        dialogueLabel.setMaxWidth(width - 40);  // Margen de 20px a cada lado
        
        // Agregar los elementos al StackPane
        getChildren().addAll(background, dialogueLabel);
        
        // Configurar las animaciones
        fadeIn = new FadeTransition(Duration.millis(500), this);
        fadeIn.setFromValue(0);
        fadeIn.setToValue(1);
        
        fadeOut = new FadeTransition(Duration.millis(500), this);
        fadeOut.setFromValue(1);
        fadeOut.setToValue(0);
        
        // Inicialmente invisible
        setOpacity(0);
    }
    
    /**
     * Muestra un diálogo
     * @param text Texto del diálogo
     * @param duration Duración en milisegundos
     */
    public void showDialogue(String text, double duration) {
        dialogueLabel.setText(text);
        fadeIn.play();
        
        // Programar el fade out después de la duración especificada
        javafx.application.Platform.runLater(() -> {
            try {
                Thread.sleep((long)duration);
                fadeOut.play();
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        });
    }
    
    /**
     * Muestra un diálogo con la duración predeterminada
     * @param text Texto del diálogo
     */
    public void showDialogue(String text) {
        showDialogue(text, 3000);  // 3 segundos por defecto
    }
    
    /**
     * Oculta el diálogo inmediatamente
     */
    public void hideDialogue() {
        fadeOut.play();
    }
}