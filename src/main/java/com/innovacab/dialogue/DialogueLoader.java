package com.innovacab.dialogue;

import java.io.IOException;
import java.io.InputStream;
import java.util.Properties;
import java.util.logging.Level;
import java.util.logging.Logger;

/**
 * Cargador de diálogos desde archivo de propiedades
 */
public class DialogueLoader {
    private static final Logger LOGGER = Logger.getLogger(DialogueLoader.class.getName());
    private final Properties dialogues;
    private static DialogueLoader instance;

    private DialogueLoader() {
        dialogues = new Properties();
        loadDialogues();
    }

    public static DialogueLoader getInstance() {
        if (instance == null) {
            instance = new DialogueLoader();
        }
        return instance;
    }

    private void loadDialogues() {
        try (InputStream input = getClass().getClassLoader().getResourceAsStream("dialogues.properties")) {
            if (input == null) {
                LOGGER.severe("No se pudo encontrar el archivo dialogues.properties");
                return;
            }
            dialogues.load(input);
        } catch (IOException e) {
            LOGGER.log(Level.SEVERE, "Error al cargar los diálogos", e);
        }
    }

    /**
     * Obtiene el diálogo de introducción de un personaje
     * @param characterId ID del personaje (ej: "cosmic_warrior", "wind_ninja")
     * @return Diálogo de introducción
     */
    public String getIntroDialogue(String characterId) {
        return dialogues.getProperty(characterId + ".intro", "...");
    }

    /**
     * Obtiene un diálogo específico de un personaje
     * @param characterId ID del personaje
     * @param dialogueNumber Número del diálogo
     * @return Diálogo del personaje
     */
    public String getDialogue(String characterId, int dialogueNumber) {
        return dialogues.getProperty(characterId + ".dialogue." + dialogueNumber, "...");
    }

    /**
     * Obtiene el diálogo de victoria de un personaje
     * @param characterId ID del personaje
     * @return Diálogo de victoria
     */
    public String getVictoryDialogue(String characterId) {
        return dialogues.getProperty(characterId + ".victory", "...");
    }

    /**
     * Obtiene el diálogo de derrota de un personaje
     * @param characterId ID del personaje
     * @return Diálogo de derrota
     */
    public String getDefeatDialogue(String characterId) {
        return dialogues.getProperty(characterId + ".defeat", "...");
    }

    /**
     * Obtiene un diálogo aleatorio para un personaje
     * @param characterId ID del personaje
     * @return Un diálogo aleatorio del personaje
     */
    public String getRandomDialogue(String characterId) {
        int dialogueCount = 5; // Asumimos que hay 5 diálogos por personaje
        int randomNumber = (int) (Math.random() * dialogueCount) + 1;
        return getDialogue(characterId, randomNumber);
    }
}