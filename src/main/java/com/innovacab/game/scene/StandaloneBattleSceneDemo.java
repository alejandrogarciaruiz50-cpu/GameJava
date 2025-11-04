package com.innovacab.game.scene;

/**
 * Versión independiente del demo de escenas de combate
 */
public class StandaloneBattleSceneDemo {
    private static final String TEST_PLAYER_ID = "player1";
    
    public static void main(String[] args) {
        System.out.println("=== Demo del Sistema de Escenas de Combate ===\n");
        
        // Simular progresión de rangos
        simulateRankProgression();
        
        System.out.println("\n=== Demo Completada ===");
    }
    
    private static void simulateRankProgression() {
        System.out.println("Simulando progresión de rangos del jugador:");
        
        // Escenarios disponibles
        String[] scenes = {
            "Cyberpunk City",
            "Ancient Dojo",
            "Space Station",
            "Crystal Cavern",
            "Destroyed City",
            "Secret Dimension",
            "Ethereal Plane"
        };
        
        // Rangos y sus requisitos
        String[] ranks = {"ROOKIE", "VETERAN", "ELITE", "MASTER", "LEGENDARY"};
        int[] matchesRequired = {10, 30, 40, 50, 100};
        double[] winRatesRequired = {0.0, 0.4, 0.5, 0.6, 0.7};
        
        // Simular progresión
        for (int i = 0; i < ranks.length; i++) {
            int matches = matchesRequired[i];
            double winRate = winRatesRequired[i];
            int wins = (int)(matches * (winRate + 0.1)); // Simulamos un rendimiento ligeramente superior
            
            System.out.printf("\nRango: %s%n", ranks[i]);
            System.out.printf("Partidas jugadas: %d%n", matches);
            System.out.printf("Victorias: %d (Tasa de victoria: %.1f%%)%n", 
                            wins, (double)wins/matches * 100);
            
            System.out.println("Escenarios desbloqueados:");
            for (int j = 0; j <= i * 2 && j < scenes.length; j++) {
                System.out.printf("- %s%n", scenes[j]);
            }
            
            // Simular efectos del escenario actual
            if (i > 0) {
                System.out.println("\nEfectos del escenario actual:");
                simulateSceneEffects(scenes[i]);
            }
        }
    }
    
    private static void simulateSceneEffects(String sceneName) {
        switch (sceneName) {
            case "Cyberpunk City":
                System.out.println("- Iluminación neón aumentada (x1.2)");
                System.out.println("- Gravedad normal");
                break;
            case "Ancient Dojo":
                System.out.println("- Viento suave (0.5)");
                System.out.println("- Iluminación tenue (0.9)");
                break;
            case "Space Station":
                System.out.println("- Gravedad reducida (0.6)");
                System.out.println("- Iluminación espacial (1.1)");
                break;
            case "Crystal Cavern":
                System.out.println("- Reflejos cristalinos (1.3)");
                System.out.println("- Sin efectos climáticos");
                break;
            case "Destroyed City":
                System.out.println("- Viento fuerte (0.8)");
                System.out.println("- Efectos de tormenta (0.6)");
                break;
            default:
                System.out.println("- Efectos especiales misteriosos");
                break;
        }
    }
}