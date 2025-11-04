package com.innovacab.game.scene;

import java.util.*;

public class SimpleGameDemo {
    private static final String[] RANKS = {"ROOKIE", "VETERAN", "ELITE", "MASTER", "LEGENDARY"};
    private static final String[] SCENES = {
        "Cyberpunk City",
        "Ancient Dojo",
        "Space Station",
        "Crystal Cavern",
        "Destroyed City",
        "Secret Dimension",
        "Ethereal Plane"
    };
    
    private static final Map<String, String[]> SCENE_EFFECTS = new HashMap<>();
    private int currentMatches = 0;
    private int victories = 0;
    
    public SimpleGameDemo() {
        initializeEffects();
    }
    
    private void initializeEffects() {
        SCENE_EFFECTS.put("Cyberpunk City", new String[]{
            "Iluminación neón aumentada (x1.2)",
            "Gravedad normal"
        });
        SCENE_EFFECTS.put("Ancient Dojo", new String[]{
            "Viento suave (0.5)",
            "Iluminación tenue (0.9)"
        });
        SCENE_EFFECTS.put("Space Station", new String[]{
            "Gravedad reducida (0.6)",
            "Iluminación espacial (1.1)"
        });
        SCENE_EFFECTS.put("Crystal Cavern", new String[]{
            "Reflejos cristalinos (1.3)",
            "Sin efectos climáticos"
        });
        SCENE_EFFECTS.put("Destroyed City", new String[]{
            "Viento fuerte (0.8)",
            "Efectos de tormenta (0.6)"
        });
    }
    
    public void simulateBattles() {
        Scanner scanner = new Scanner(System.in);
        
        while (true) {
            clearScreen();
            displayStatus();
            
            System.out.println("\n¿Qué deseas hacer?");
            System.out.println("1. Combatir");
            System.out.println("2. Ver efectos del escenario actual");
            System.out.println("3. Salir");
            
            System.out.print("\nElige una opción (1-3): ");
            String choice = scanner.nextLine();
            
            if (choice.equals("3")) {
                break;
            }
            
            switch (choice) {
                case "1":
                    simulateBattle();
                    break;
                case "2":
                    showCurrentSceneEffects();
                    break;
                default:
                    System.out.println("\nOpción no válida. Intenta de nuevo.");
            }
            
            System.out.println("\nPresiona ENTER para continuar...");
            scanner.nextLine();
        }
    }
    
    private void simulateBattle() {
        currentMatches++;
        if (Math.random() < 0.6) { // 60% de probabilidad de victoria
            victories++;
            System.out.println("\n¡Victoria en el combate!");
        } else {
            System.out.println("\nDerrota en el combate. ¡Sigue intentando!");
        }
    }
    
    private void displayStatus() {
        String currentRank = getCurrentRank();
        System.out.println("=== Battle Scene Game ===");
        System.out.println("\nEstadísticas del Jugador:");
        System.out.printf("Rango: %s%n", currentRank);
        System.out.printf("Partidas: %d | Victorias: %d%n", currentMatches, victories);
        System.out.printf("Tasa de Victoria: %.1f%%%n", currentMatches > 0 ? (victories * 100.0 / currentMatches) : 0);
        
        System.out.println("\nEscenarios Desbloqueados:");
        List<String> unlockedScenes = getUnlockedScenes();
        for (String scene : unlockedScenes) {
            System.out.println("• " + scene);
        }
    }
    
    private void showCurrentSceneEffects() {
        String currentScene = getCurrentScene();
        System.out.println("\nEfectos del Escenario Actual: " + currentScene);
        String[] effects = SCENE_EFFECTS.getOrDefault(currentScene, new String[]{"Sin efectos especiales"});
        for (String effect : effects) {
            System.out.println("⚡ " + effect);
        }
    }
    
    private String getCurrentRank() {
        if (currentMatches < 10) return "ROOKIE";
        double winRate = (double) victories / currentMatches;
        if (currentMatches >= 100 && winRate >= 0.7) return "LEGENDARY";
        if (currentMatches >= 50 && winRate >= 0.6) return "MASTER";
        if (currentMatches >= 40 && winRate >= 0.5) return "ELITE";
        if (currentMatches >= 30 && winRate >= 0.4) return "VETERAN";
        return "ROOKIE";
    }
    
    private List<String> getUnlockedScenes() {
        List<String> unlocked = new ArrayList<>();
        int rankIndex = Arrays.asList(RANKS).indexOf(getCurrentRank());
        
        for (int i = 0; i <= Math.min(SCENES.length - 1, rankIndex * 2 + 1); i++) {
            unlocked.add(SCENES[i]);
        }
        
        return unlocked;
    }
    
    private String getCurrentScene() {
        List<String> unlocked = getUnlockedScenes();
        if (unlocked.isEmpty()) return "Campo de Entrenamiento";
        return unlocked.get(unlocked.size() - 1);
    }
    
    private void clearScreen() {
        for (int i = 0; i < 50; i++) System.out.println();
    }
    
    public static void main(String[] args) {
        SimpleGameDemo game = new SimpleGameDemo();
        game.simulateBattles();
    }
}