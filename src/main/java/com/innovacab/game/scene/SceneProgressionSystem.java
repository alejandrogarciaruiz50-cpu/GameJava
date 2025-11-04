package com.innovacab.game.scene;

import java.util.*;

public class SceneProgressionSystem {
    private final Map<String, Integer> playerRanks;
    private final Map<String, List<String>> rankUnlocks;
    private final Map<String, Integer> scenePopularity;
    
    public SceneProgressionSystem() {
        this.playerRanks = new HashMap<>();
        this.rankUnlocks = new HashMap<>();
        this.scenePopularity = new HashMap<>();
        initializeRankUnlocks();
    }
    
    private void initializeRankUnlocks() {
        // Define scene unlocks for different ranks
        rankUnlocks.put("ROOKIE", Arrays.asList("cyberpunk_city", "ancient_dojo"));
        rankUnlocks.put("VETERAN", Arrays.asList("space_station"));
        rankUnlocks.put("ELITE", Arrays.asList("crystal_cavern"));
        rankUnlocks.put("MASTER", Arrays.asList("destroyed_city"));
        rankUnlocks.put("LEGENDARY", Arrays.asList("secret_dimension", "ethereal_plane"));
    }
    
    public void updatePlayerRank(String playerId, int matchesWon, int totalMatches) {
        double winRate = (double) matchesWon / totalMatches;
        String newRank;
        
        if (totalMatches < 20) {
            newRank = "ROOKIE";
        } else if (winRate >= 0.6 && totalMatches >= 50) {
            newRank = "MASTER";
        } else if (winRate >= 0.5 && totalMatches >= 40) {
            newRank = "ELITE";
        } else if (winRate >= 0.4 && totalMatches >= 30) {
            newRank = "VETERAN";
        } else {
            newRank = "ROOKIE";
        }
        
        if (winRate >= 0.7 && totalMatches >= 100) {
            newRank = "LEGENDARY";
        }
        
        playerRanks.put(playerId, getRankValue(newRank));
    }
    
    private int getRankValue(String rank) {
        return switch (rank) {
            case "ROOKIE" -> 1;
            case "VETERAN" -> 2;
            case "ELITE" -> 3;
            case "MASTER" -> 4;
            case "LEGENDARY" -> 5;
            default -> 0;
        };
    }
    
    public List<String> getUnlockedScenes(String playerId) {
        int playerRank = playerRanks.getOrDefault(playerId, 1);
        List<String> unlockedScenes = new ArrayList<>();
        
        for (Map.Entry<String, List<String>> entry : rankUnlocks.entrySet()) {
            if (getRankValue(entry.getKey()) <= playerRank) {
                unlockedScenes.addAll(entry.getValue());
            }
        }
        
        return unlockedScenes;
    }
    
    public void recordScenePlay(String sceneId) {
        scenePopularity.merge(sceneId, 1, Integer::sum);
    }
    
    public Map<String, Integer> getScenePopularityStats() {
        return new HashMap<>(scenePopularity);
    }
    
    public boolean isSceneUnlocked(String playerId, String sceneId) {
        return getUnlockedScenes(playerId).contains(sceneId);
    }
    
    public String getPlayerRankTitle(String playerId) {
        int rank = playerRanks.getOrDefault(playerId, 1);
        return switch (rank) {
            case 1 -> "ROOKIE";
            case 2 -> "VETERAN";
            case 3 -> "ELITE";
            case 4 -> "MASTER";
            case 5 -> "LEGENDARY";
            default -> "UNRANKED";
        };
    }
}