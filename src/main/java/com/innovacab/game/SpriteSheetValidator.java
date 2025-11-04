package com.innovacab.game;

import javafx.scene.image.Image;
import javafx.scene.image.PixelReader;
import javafx.scene.image.WritableImage;
import java.io.IOException;
import java.io.InputStream;
import java.util.HashMap;
import java.util.Map;

/**
 * Utilidad para validar y procesar spritesheets
 */
public class SpriteSheetValidator {
    private static final int EXPECTED_WIDTH = 512;
    private static final int EXPECTED_HEIGHT = 512;
    private static final int FRAME_SIZE = 128;
    
    private static final Map<String, String[]> characterColors = new HashMap<>();
    
    static {
        // Definir colores principales para cada personaje
        characterColors.put("cosmic_warrior", new String[]{"#1E90FF", "#9370DB", "#FFD700"});
        characterColors.put("wind_ninja", new String[]{"#00A86B", "#708090", "#F0FFFF"});
        characterColors.put("storm_master", new String[]{"#00FFFF", "#4682B4", "#FFD700"});
        characterColors.put("crystal_titan", new String[]{"#B0E0E6", "#708090", "#E6E6FA"});
        characterColors.put("element_sage", new String[]{"#FF4500", "#228B22", "#1E90FF"});
    }
    
    /**
     * Valida las dimensiones y formato del spritesheet
     */
    public static boolean validateSpriteSheet(Image spritesheet, String characterName) {
        if (spritesheet == null) {
            System.err.println("Error: Spritesheet is null for " + characterName);
            return false;
        }
        
        // Verificar dimensiones
        if (spritesheet.getWidth() != EXPECTED_WIDTH || spritesheet.getHeight() != EXPECTED_HEIGHT) {
            System.err.println("Error: Invalid dimensions for " + characterName + 
                             " spritesheet. Expected 512x512, got " + 
                             spritesheet.getWidth() + "x" + spritesheet.getHeight());
            return false;
        }
        
        return true;
    }
    
    /**
     * Extrae un frame específico del spritesheet
     */
    public static Image extractFrame(Image spritesheet, int row, int col) {
        if (!validateSpriteSheet(spritesheet, "unknown")) {
            return null;
        }
        
        PixelReader reader = spritesheet.getPixelReader();
        WritableImage frame = new WritableImage(FRAME_SIZE, FRAME_SIZE);
        
        int sourceX = col * FRAME_SIZE;
        int sourceY = row * FRAME_SIZE;
        
        frame.getPixelWriter().setPixels(
            0, 0, FRAME_SIZE, FRAME_SIZE,
            reader,
            sourceX, sourceY
        );
        
        return frame;
    }
    
    /**
     * Verifica que el spritesheet use la paleta de colores correcta
     */
    public static boolean validateColors(Image spritesheet, String characterName) {
        String[] expectedColors = characterColors.get(characterName);
        if (expectedColors == null) {
            System.err.println("Error: No color palette defined for " + characterName);
            return false;
        }
        
        // Implementar verificación de colores dominantes
        // Esta es una implementación simplificada
        PixelReader reader = spritesheet.getPixelReader();
        Map<String, Integer> colorCount = new HashMap<>();
        
        for (int y = 0; y < EXPECTED_HEIGHT; y++) {
            for (int x = 0; x < EXPECTED_WIDTH; x++) {
                javafx.scene.paint.Color color = reader.getColor(x, y);
                String hex = String.format("#%02X%02X%02X",
                    (int)(color.getRed() * 255),
                    (int)(color.getGreen() * 255),
                    (int)(color.getBlue() * 255));
                
                colorCount.merge(hex, 1, Integer::sum);
            }
        }
        
        // Verificar que los colores principales estén presentes
        boolean foundAllColors = true;
        for (String expectedColor : expectedColors) {
            boolean found = colorCount.keySet().stream()
                .anyMatch(c -> colorSimilar(c, expectedColor));
            
            if (!found) {
                System.err.println("Warning: Missing expected color " + expectedColor +
                                 " in " + characterName + " spritesheet");
                foundAllColors = false;
            }
        }
        
        return foundAllColors;
    }
    
    /**
     * Compara dos colores con cierta tolerancia
     */
    private static boolean colorSimilar(String c1, String c2) {
        try {
            javafx.scene.paint.Color color1 = javafx.scene.paint.Color.web(c1);
            javafx.scene.paint.Color color2 = javafx.scene.paint.Color.web(c2);
            
            double tolerance = 0.1; // 10% de tolerancia
            
            return Math.abs(color1.getRed() - color2.getRed()) <= tolerance &&
                   Math.abs(color1.getGreen() - color2.getGreen()) <= tolerance &&
                   Math.abs(color1.getBlue() - color2.getBlue()) <= tolerance;
        } catch (Exception e) {
            return false;
        }
    }
    
    /**
     * Carga y valida un spritesheet
     */
    public static Image loadAndValidateSpriteSheet(String characterName) {
        String path = "/sprites/" + characterName + "_spritesheet.png";
        
        try (InputStream is = SpriteSheetValidator.class.getResourceAsStream(path)) {
            if (is == null) {
                System.err.println("Error: Could not find spritesheet for " + characterName);
                return null;
            }
            
            Image spritesheet = new Image(is);
            
            if (!validateSpriteSheet(spritesheet, characterName)) {
                return null;
            }
            
            if (!validateColors(spritesheet, characterName)) {
                System.err.println("Warning: Color palette validation failed for " + characterName);
                // Continuamos a pesar del warning
            }
            
            return spritesheet;
        } catch (IOException e) {
            System.err.println("Error loading spritesheet for " + characterName + ": " + e.getMessage());
            return null;
        }
    }
}