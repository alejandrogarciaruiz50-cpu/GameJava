package com.innovacab.game.scene;

import com.innovacab.game.ParticleSystem;
import java.util.HashMap;
import java.util.Map;

public class SceneEffects {
    private final ParticleSystem particleSystem;
    private final Map<String, Float> environmentModifiers;
    
    public SceneEffects() {
        this.particleSystem = new ParticleSystem();
        this.environmentModifiers = new HashMap<>();
        initializeDefaultEffects();
    }

    private void initializeDefaultEffects() {
        // Initialize default environmental modifiers
        environmentModifiers.put("wind_strength", 0.0f);
        environmentModifiers.put("gravity_modifier", 1.0f);
        environmentModifiers.put("lighting_intensity", 1.0f);
        environmentModifiers.put("weather_effect", 0.0f);
    }

    public void applySceneTransitionEffect(String fromSceneId, String toSceneId, float duration) {
        // Apply fade out effect
        particleSystem.createEffect("fade_out", 0.5f);
        
        // Apply scene-specific transition effects
        switch (toSceneId) {
            case "cyberpunk_city":
                applyDigitalTransitionEffect();
                break;
            case "ancient_dojo":
                applyTraditionalTransitionEffect();
                break;
            case "space_station":
                applySpaceTransitionEffect();
                break;
            case "crystal_cavern":
                applyCrystalTransitionEffect();
                break;
            case "destroyed_city":
                applyRuinsTransitionEffect();
                break;
        }
        
        // Apply fade in effect
        particleSystem.createEffect("fade_in", 0.5f);
    }

    private void applyDigitalTransitionEffect() {
        particleSystem.createEffect("digital_distortion", 1.0f);
        particleSystem.createEffect("pixel_scatter", 0.8f);
    }

    private void applyTraditionalTransitionEffect() {
        particleSystem.createEffect("cherry_blossom", 1.2f);
        particleSystem.createEffect("ink_wash", 0.9f);
    }

    private void applySpaceTransitionEffect() {
        particleSystem.createEffect("star_field", 1.0f);
        particleSystem.createEffect("warp_speed", 0.7f);
    }

    private void applyCrystalTransitionEffect() {
        particleSystem.createEffect("crystal_shatter", 0.8f);
        particleSystem.createEffect("light_refraction", 1.0f);
    }

    private void applyRuinsTransitionEffect() {
        particleSystem.createEffect("dust_storm", 1.1f);
        particleSystem.createEffect("debris_scatter", 0.9f);
    }

    public void updateEnvironmentModifiers(String sceneId) {
        switch (sceneId) {
            case "cyberpunk_city":
                setEnvironmentModifier("lighting_intensity", 1.2f);
                setEnvironmentModifier("gravity_modifier", 1.0f);
                break;
            case "ancient_dojo":
                setEnvironmentModifier("wind_strength", 0.5f);
                setEnvironmentModifier("lighting_intensity", 0.9f);
                break;
            case "space_station":
                setEnvironmentModifier("gravity_modifier", 0.6f);
                setEnvironmentModifier("lighting_intensity", 1.1f);
                break;
            case "crystal_cavern":
                setEnvironmentModifier("lighting_intensity", 1.3f);
                setEnvironmentModifier("weather_effect", 0.0f);
                break;
            case "destroyed_city":
                setEnvironmentModifier("wind_strength", 0.8f);
                setEnvironmentModifier("weather_effect", 0.6f);
                break;
        }
    }

    public void setEnvironmentModifier(String modifierName, float value) {
        environmentModifiers.put(modifierName, value);
    }

    public float getEnvironmentModifier(String modifierName) {
        return environmentModifiers.getOrDefault(modifierName, 1.0f);
    }
}