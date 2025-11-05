package com.innovacab.game.scene;

import java.util.*;
import com.innovacab.game.TransitionManager;

public class SceneManager {
    private final List<BattleScene> availableScenes;
    private final Map<String, Integer> scenePlayCount;
    private final TransitionManager transitionManager;
    private BattleScene currentScene;
    private int matchesPlayed;
    private static final int MATCHES_BEFORE_CHANGE = 10;

    public SceneManager() {
        this.availableScenes = new ArrayList<>();
        this.scenePlayCount = new HashMap<>();
        this.transitionManager = new TransitionManager();
        this.matchesPlayed = 0;
        initializeDefaultScenes();
    }

    private void initializeDefaultScenes() {
        // Initialize with default anime-themed battle scenes
        addScene(createScene("cyberpunk_city", "Cyber City", "futuristic"));
        addScene(createScene("ancient_dojo", "Ancient Dojo", "traditional"));
        addScene(createScene("space_station", "Orbital Arena", "sci-fi"));
        addScene(createScene("crystal_cavern", "Crystal Cavern", "fantasy"));
        addScene(createScene("destroyed_city", "Ruins of War", "post-apocalyptic"));
    }

    private BattleScene createScene(String id, String name, String theme) {
        BattleScene scene = new BattleScene(id, name, theme);
        // Add default environmental effects
        scene.addEnvironmentalEffect("gravity", 1.0f);
        scene.addEnvironmentalEffect("visibility", 1.0f);
        scene.addEnvironmentalEffect("terrain_difficulty", 1.0f);
        return scene;
    }

    public void addScene(BattleScene scene) {
        availableScenes.add(scene);
        scenePlayCount.put(scene.getSceneId(), 0);
    }

    public void matchCompleted() {
        matchesPlayed++;
        String currentSceneId = currentScene.getSceneId();
        scenePlayCount.put(currentSceneId, scenePlayCount.get(currentSceneId) + 1);

        if (matchesPlayed % MATCHES_BEFORE_CHANGE == 0) {
            rotateScene();
        }
    }

    public void rotateScene() {
        List<BattleScene> unlockedScenes = availableScenes.stream()
                .filter(BattleScene::isUnlocked)
                .toList();
        
        if (unlockedScenes.isEmpty()) {
            return;
        }

        Random random = new Random();
        BattleScene nextScene;
        do {
            nextScene = unlockedScenes.get(random.nextInt(unlockedScenes.size()));
        } while (unlockedScenes.size() > 1 && nextScene == currentScene);

        transitionToScene(nextScene);
    }

    public void transitionToScene(BattleScene newScene) {
        if (currentScene != null) {
            transitionManager.startTransition(
                currentScene.getSceneId(),
                newScene.getSceneId(),
                1.0, // duración de 1 segundo
                () -> currentScene = newScene // callback cuando termine la transición
            );
        } else {
            currentScene = newScene;
        }
    }

    public Map<String, Integer> getSceneStatistics() {
        return new HashMap<>(scenePlayCount);
    }

    public void unlockScene(String sceneId) {
        availableScenes.stream()
                .filter(scene -> scene.getSceneId().equals(sceneId))
                .findFirst()
                .ifPresent(scene -> scene.setUnlocked(true));
    }

    public BattleScene getCurrentScene() {
        return currentScene;
    }

    public List<BattleScene> getAvailableScenes() {
        return new ArrayList<>(availableScenes);
    }
}