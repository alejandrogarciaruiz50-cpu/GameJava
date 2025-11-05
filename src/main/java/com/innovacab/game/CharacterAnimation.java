package com.innovacab.game;

import javafx.scene.image.Image;
import javafx.geometry.Rectangle2D;
import javafx.scene.canvas.GraphicsContext;

/**
 * Maneja las animaciones de los personajes en la pantalla de selección
 */
public class CharacterAnimation {
    private final String characterName;
    private final Image spriteSheet;
    private final int frameWidth;
    private final int frameHeight;
    private final int framesPerRow;
    private final int totalFrames;
    
    private double x;
    private double y;
    private double scale = 1.0;
    
    // Mapeo de animaciones a filas en el spritesheet
    private static final int IDLE_ROW = 0;
    private static final int HOVER_ROW = 1;
    private static final int SELECTED_ROW = 2;
    private static final int SPECIAL_ROW = 3;
    
    public CharacterAnimation(String characterName, Image spriteSheet, int frameWidth, int frameHeight, int framesPerRow, int totalFrames) {
        this.characterName = characterName;
        this.spriteSheet = spriteSheet;
        this.frameWidth = frameWidth;
        this.frameHeight = frameHeight;
        this.framesPerRow = framesPerRow;
        this.totalFrames = totalFrames;
    }
    
    public Rectangle2D getFrame(String animationType, int frameNumber) {
        int row;
        switch (animationType.toLowerCase()) {
            case "idle":
                row = IDLE_ROW;
                break;
            case "hover":
                row = HOVER_ROW;
                break;
            case "selected":
                row = SELECTED_ROW;
                break;
            case "special":
                row = SPECIAL_ROW;
                break;
            default:
                row = IDLE_ROW;
        }
        
        frameNumber = frameNumber % getFrameCount(animationType);
        
        int col = frameNumber % framesPerRow;
        int actualRow = row + (frameNumber / framesPerRow);
        
        return new Rectangle2D(
            col * frameWidth,
            actualRow * frameHeight,
            frameWidth,
            frameHeight
        );
    }
    
    public int getFrameCount(String animationType) {
        switch (animationType.toLowerCase()) {
            case "idle":
                return 4;  // Animación de espera suave
            case "hover":
                return 6;  // Animación al pasar el mouse
            case "selected":
                return 8;  // Animación cuando está seleccionado
            case "special":
                return 12; // Animación especial más larga
            default:
                return 4;
        }
    }
    
    public Image getSpriteSheet() {
        return spriteSheet;
    }
    
    public int getFrameWidth() {
        return frameWidth;
    }
    
    public int getFrameHeight() {
        return frameHeight;
    }
    
    public String getCharacterName() {
        return characterName;
    }

    public double getX() {
        return x;
    }

    public void setX(double x) {
        this.x = x;
    }

    public double getY() {
        return y;
    }

    public void setY(double y) {
        this.y = y;
    }

    public double getScale() {
        return scale;
    }

    public void setScale(double scale) {
        this.scale = scale;
    }

    public void render(GraphicsContext gc) {
        gc.save();
        gc.translate(x, y);
        gc.scale(scale, scale);
        gc.drawImage(
            spriteSheet,
            0, 0, frameWidth, frameHeight,  // source rectangle
            -frameWidth/2, -frameHeight/2,   // destination position (centered)
            frameWidth, frameHeight          // destination dimensions
        );
        gc.restore();
    }
}