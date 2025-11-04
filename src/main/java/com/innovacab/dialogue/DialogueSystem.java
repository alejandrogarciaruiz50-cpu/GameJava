package com.innovacab.dialogue;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

/**
 * Sistema de diálogos para los personajes del juego
 */
public class DialogueSystem {
    private static DialogueSystem instance;
    private final Map<String, List<String>> characterDialogues;
    private final Map<String, String> introDialogues;
    
    private DialogueSystem() {
        characterDialogues = new HashMap<>();
        introDialogues = new HashMap<>();
        initializeDialogues();
    }
    
    public static DialogueSystem getInstance() {
        if (instance == null) {
            instance = new DialogueSystem();
        }
        return instance;
    }
    
    private void initializeDialogues() {
        // Diálogos de introducción para cada personaje
        introDialogues.put("Samurai", "¡Mi espada está lista para proteger a los inocentes!");
        introDialogues.put("Ninja", "Las sombras son mi hogar, el sigilo mi aliado...");
        introDialogues.put("Mago", "Los secretos del universo fluyen a través de mí.");
        introDialogues.put("Guerrero", "¡Por el honor y la gloria del combate!");
        introDialogues.put("Arquero", "Mis flechas nunca fallan su objetivo.");
        
        // Diálogos adicionales para cada personaje
        List<String> samuraiDialogues = new ArrayList<>();
        samuraiDialogues.add("El camino del guerrero es inquebrantable.");
        samuraiDialogues.add("¡Mi honor guía mi espada!");
        samuraiDialogues.add("La victoria requiere disciplina y determinación.");
        characterDialogues.put("Samurai", samuraiDialogues);
        
        List<String> ninjaDialogues = new ArrayList<>();
        ninjaDialogues.add("El silencio es mi mejor arma.");
        ninjaDialogues.add("Como el viento, imposible de atrapar.");
        ninjaDialogues.add("Las sombras me protegen.");
        characterDialogues.put("Ninja", ninjaDialogues);
        
        List<String> magoDialogues = new ArrayList<>();
        magoDialogues.add("¡Contempla el poder de la magia antigua!");
        magoDialogues.add("La sabiduría es más poderosa que cualquier hechizo.");
        magoDialogues.add("Los elementos responden a mi llamado.");
        characterDialogues.put("Mago", magoDialogues);
        
        List<String> guerreroDialogues = new ArrayList<>();
        guerreroDialogues.add("¡A la batalla!");
        guerreroDialogues.add("Mi fuerza es inquebrantable.");
        guerreroDialogues.add("¡Por la victoria!");
        characterDialogues.put("Guerrero", guerreroDialogues);
        
        List<String> arqueroDialogues = new ArrayList<>();
        arqueroDialogues.add("El viento guía mis flechas.");
        arqueroDialogues.add("La precisión es mi virtud.");
        arqueroDialogues.add("Desde la distancia, soy letal.");
        characterDialogues.put("Arquero", arqueroDialogues);
    }
    
    /**
     * Obtiene el diálogo de introducción de un personaje
     * @param characterName Nombre del personaje
     * @return Diálogo de introducción
     */
    public String getIntroDialogue(String characterName) {
        return introDialogues.getOrDefault(characterName, 
            "...");  // Diálogo por defecto si no se encuentra
    }
    
    /**
     * Obtiene un diálogo aleatorio para un personaje
     * @param characterName Nombre del personaje
     * @return Diálogo aleatorio del personaje
     */
    public String getRandomDialogue(String characterName) {
        List<String> dialogues = characterDialogues.get(characterName);
        if (dialogues == null || dialogues.isEmpty()) {
            return "...";
        }
        int randomIndex = (int)(Math.random() * dialogues.size());
        return dialogues.get(randomIndex);
    }
    
    /**
     * Agrega un nuevo diálogo para un personaje
     * @param characterName Nombre del personaje
     * @param dialogue Nuevo diálogo
     */
    public void addDialogue(String characterName, String dialogue) {
        characterDialogues.computeIfAbsent(characterName, k -> new ArrayList<>())
                         .add(dialogue);
    }
    
    /**
     * Establece el diálogo de introducción para un personaje
     * @param characterName Nombre del personaje
     * @param dialogue Diálogo de introducción
     */
    public void setIntroDialogue(String characterName, String dialogue) {
        introDialogues.put(characterName, dialogue);
    }
}