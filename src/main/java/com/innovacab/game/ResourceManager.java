package com.innovacab.game;

import javafx.scene.image.Image;
import javafx.scene.image.WritableImage;
import javafx.scene.image.PixelReader;
import javafx.geometry.Rectangle2D;
import java.io.InputStream;
import java.util.Properties;
import java.util.HashMap;
import java.util.Map;

public class ResourceManager {
    private static ResourceManager instance;
    private final Properties config;
    private final Map<String, Image> imageCache;
    private final Map<String, CharacterAnimation> animationCache;
    
    private ResourceManager() {
        config = new Properties();
        imageCache = new HashMap<>();
        animationCache = new HashMap<>();
        loadConfiguration();
    }
    
    public static ResourceManager getInstance() {
        if (instance == null) {
            instance = new ResourceManager();
        }
        return instance;
    }
    
    private void loadConfiguration() {
        try (InputStream input = getClass().getResourceAsStream("/characters.properties")) {
            config.load(input);
        } catch (Exception e) {
            System.err.println("Error loading configuration: " + e.getMessage());
        }
    }
    
    public Image loadSprite(String character, String animation, int frame) {
        CharacterAnimation characterAnim = getCharacterAnimation(character);
        if (characterAnim != null) {
            Rectangle2D frameRect = characterAnim.getFrame(animation, frame);
            Image spritesheet = characterAnim.getSpriteSheet();
            
            // Retorna el frame específico del spritesheet
            // Crear una nueva imagen con el frame recortado
            Image frameImage = new WritableImage(
                spritesheet.getPixelReader(),
                (int)frameRect.getMinX(),
                (int)frameRect.getMinY(),
                (int)frameRect.getWidth(),
                (int)frameRect.getHeight()
            );
            return frameImage;
        }
        return null;
    }
    
    private CharacterAnimation getCharacterAnimation(String character) {
        return animationCache.computeIfAbsent(character, k -> {
            String path = String.format("/sprites/%s_spritesheet.png", character);
            try (InputStream is = getClass().getResourceAsStream(path)) {
                if (is != null) {
                    Image spritesheet = new Image(is);
                    int frameWidth = Integer.parseInt(config.getProperty(character + ".frame.width", "64"));
                    int frameHeight = Integer.parseInt(config.getProperty(character + ".frame.height", "64"));
                    int framesPerRow = Integer.parseInt(config.getProperty(character + ".frames.per.row", "4"));
                    int totalFrames = Integer.parseInt(config.getProperty(character + ".total.frames", "24"));
                    
                    return new CharacterAnimation(character, spritesheet, 
                        frameWidth, frameHeight, framesPerRow, totalFrames);
                }
            } catch (Exception e) {
                System.err.println("Error loading character animation: " + path);
            }
            return null;
        });
    }
    
    public Image loadEffect(String effectName, int frame) {
        String key = String.format("effect_%s_%d", effectName, frame);
        return imageCache.computeIfAbsent(key, k -> {
            String path = String.format("/effects/%s_%d.png", effectName, frame);
            try (InputStream is = getClass().getResourceAsStream(path)) {
                if (is != null) {
                    return new Image(is);
                }
            } catch (Exception e) {
                System.err.println("Error loading effect: " + path);
            }
            return null;
        });
    }
    
    public int getSpriteSize(String character) {
        return Integer.parseInt(config.getProperty(character + ".sprite.size", "64"));
    }
    
    public int getFrameCount(String character, String animation) {
        return Integer.parseInt(config.getProperty(
            character + ".sprite.frames." + animation, "8"));
    }
    
    public int getEffectFrameCount(String character, String effect) {
        return Integer.parseInt(config.getProperty(
            character + ".effects." + effect + ".frames", "8"));
    }
    
    public void clearCache() {
        imageCache.clear();
    }
}