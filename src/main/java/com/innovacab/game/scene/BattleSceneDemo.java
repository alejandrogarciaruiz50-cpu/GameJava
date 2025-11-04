package com.innovacab.game.scene;

public class BattleSceneDemo {
    private final SceneManager sceneManager;
    private final SceneProgressionSystem progressionSystem;
    private static final String TEST_PLAYER_ID = "player1";

    public BattleSceneDemo() {
        this.sceneManager = new SceneManager();
        this.progressionSystem = new SceneProgressionSystem();
    }

    public void runDemo() {
        System.out.println("=== Iniciando Demo del Sistema de Escenas de Combate ===\n");

        // Simular progresión del jugador
        simulatePlayerProgression();

        // Simular múltiples combates
        simulateMatches(25);

        // Mostrar estadísticas
        displayStatistics();
    }

    private void simulatePlayerProgression() {
        System.out.println("--- Simulando Progresión del Jugador ---");
        
        // Simular diferentes niveles de progreso
        int[][] progressionStages = {
            {10, 6},   // 6 victorias de 10 partidas
            {20, 12},  // 12 victorias de 20 partidas
            {35, 24},  // 24 victorias de 35 partidas
            {50, 35},  // 35 victorias de 50 partidas
            {100, 75}  // 75 victorias de 100 partidas
        };

        for (int[] stage : progressionStages) {
            progressionSystem.updatePlayerRank(TEST_PLAYER_ID, stage[1], stage[0]);
            String rank = progressionSystem.getPlayerRankTitle(TEST_PLAYER_ID);
            System.out.printf("Progreso: %d victorias de %d partidas - Rango: %s%n", 
                            stage[1], stage[0], rank);
            
            // Mostrar escenarios desbloqueados en cada etapa
            System.out.println("Escenarios desbloqueados:");
            for (String scene : progressionSystem.getUnlockedScenes(TEST_PLAYER_ID)) {
                System.out.println("- " + scene);
            }
            System.out.println();
        }
    }

    private void simulateMatches(int numberOfMatches) {
        System.out.println("\n--- Simulando " + numberOfMatches + " Combates ---");
        
        for (int i = 1; i <= numberOfMatches; i++) {
            BattleScene currentScene = sceneManager.getCurrentScene();
            if (currentScene != null) {
                System.out.printf("Combate %d - Escenario: %s%n", 
                                i, currentScene.getSceneName());
                
                // Simular efectos ambientales
                float gravity = currentScene.getEnvironmentalEffect("gravity");
                System.out.printf("Efectos ambientales - Gravedad: %.1f%n", gravity);
            }

            // Registrar completación del combate
            sceneManager.matchCompleted();
            
            // Si es múltiplo de 10, mostrar cambio de escenario
            if (i % 10 == 0) {
                System.out.println("\n¡Rotación de escenario después de 10 combates!\n");
            }
            
            // Pequeña pausa entre combates para simular tiempo real
            try {
                Thread.sleep(500);
            } catch (InterruptedException e) {
                Thread.currentThread().interrupt();
            }
        }
    }

    private void displayStatistics() {
        System.out.println("\n=== Estadísticas Finales ===");
        
        // Mostrar estadísticas de uso de escenarios
        System.out.println("\nEstadísticas de uso de escenarios:");
        var sceneStats = sceneManager.getSceneStatistics();
        sceneStats.forEach((sceneId, count) -> 
            System.out.printf("- %s: %d combates%n", sceneId, count));

        // Mostrar popularidad de escenarios
        System.out.println("\nPopularidad de escenarios:");
        var popularityStats = progressionSystem.getScenePopularityStats();
        popularityStats.forEach((sceneId, popularity) -> 
            System.out.printf("- %s: %d puntos de popularidad%n", sceneId, popularity));

        // Mostrar rango final del jugador
        System.out.println("\nRango final del jugador: " + 
                          progressionSystem.getPlayerRankTitle(TEST_PLAYER_ID));
    }

    public static void main(String[] args) {
        BattleSceneDemo demo = new BattleSceneDemo();
        demo.runDemo();
    }
}