package com.innovacab.game.scene;

/**
 * Demo simplificada del sistema de escenas de combate
 */
public class SimpleBattleSceneDemo {
    private final SceneProgressionSystem progressionSystem;
    private static final String TEST_PLAYER_ID = "player1";

    public SimpleBattleSceneDemo() {
        this.progressionSystem = new SceneProgressionSystem();
    }

    public void runDemo() {
        System.out.println("=== Iniciando Demo Simplificada del Sistema de Escenas de Combate ===\n");

        // Simular progresión del jugador
        simulatePlayerProgression();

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

    private void displayStatistics() {
        System.out.println("\n=== Estadísticas Finales ===");
        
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
        SimpleBattleSceneDemo demo = new SimpleBattleSceneDemo();
        demo.runDemo();
    }
}