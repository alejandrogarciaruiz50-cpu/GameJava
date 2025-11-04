package com.innovacab.game.scene;

import java.util.Map;
import java.util.HashMap;

public class BattleScene {
    private String sceneId;
    private String sceneName;
    private String themeType;
    private Map<String, Float> environmentalEffects;
    private boolean isUnlocked;
    private Map<String, Object> interactiveElements;

    public BattleScene(String sceneId, String sceneName, String themeType) {
        this.sceneId = sceneId;
        this.sceneName = sceneName;
        this.themeType = themeType;
        this.environmentalEffects = new HashMap<>();
        this.interactiveElements = new HashMap<>();
        this.isUnlocked = false;
    }

    public void addEnvironmentalEffect(String effectType, float value) {
        environmentalEffects.put(effectType, value);
    }

    public void addInteractiveElement(String elementId, Object element) {
        interactiveElements.put(elementId, element);
    }

    public float getEnvironmentalEffect(String effectType) {
        return environmentalEffects.getOrDefault(effectType, 0.0f);
    }

    public boolean hasInteractiveElement(String elementId) {
        return interactiveElements.containsKey(elementId);
    }

    public String getSceneId() {
        return sceneId;
    }

    public String getSceneName() {
        return sceneName;
    }

    public String getThemeType() {
        return themeType;
    }

    public boolean isUnlocked() {
        return isUnlocked;
    }

    public void setUnlocked(boolean unlocked) {
        this.isUnlocked = unlocked;
    }
}