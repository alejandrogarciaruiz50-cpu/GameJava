package com.innovacab.game.scene;

import javafx.application.Application;
import javafx.geometry.Insets;
import javafx.geometry.Pos;
import javafx.scene.Scene;
import javafx.scene.control.*;
import javafx.scene.layout.*;
import javafx.scene.paint.Color;
import javafx.stage.Stage;
import javafx.animation.Timeline;
import javafx.animation.KeyFrame;
import javafx.util.Duration;
import javafx.scene.text.Font;
import javafx.scene.text.FontWeight;

public class BattleSceneGUI extends Application {
    private final SceneProgressionSystem progressionSystem;
    private VBox sceneInfoBox;
    private Label rankLabel;
    private Label matchesLabel;
    private VBox scenesListBox;
    private VBox effectsBox;
    private ProgressBar progressBar;
    private int currentMatches = 0;
    private int victories = 0;

    public BattleSceneGUI() {
        this.progressionSystem = new SceneProgressionSystem();
    }

    @Override
    public void start(Stage primaryStage) {
        primaryStage.setTitle("Battle Scene Game");

        // Panel principal
        BorderPane mainLayout = new BorderPane();
        mainLayout.setStyle("-fx-background-color: #2b2b2b;");

        // Panel superior con información del jugador
        VBox topPanel = createTopPanel();
        mainLayout.setTop(topPanel);

        // Panel central con información de escenas
        VBox centerPanel = createCenterPanel();
        mainLayout.setCenter(centerPanel);

        // Panel inferior con controles
        HBox bottomPanel = createBottomPanel();
        mainLayout.setBottom(bottomPanel);

        Scene scene = new Scene(mainLayout, 800, 600);
        primaryStage.setScene(scene);
        primaryStage.show();

        // Inicializar estado
        updatePlayerInfo();
    }

    private VBox createTopPanel() {
        VBox topPanel = new VBox(10);
        topPanel.setAlignment(Pos.CENTER);
        topPanel.setPadding(new Insets(20));
        topPanel.setStyle("-fx-background-color: #1a1a1a;");

        rankLabel = new Label("Rango: ROOKIE");
        rankLabel.setFont(Font.font("Arial", FontWeight.BOLD, 24));
        rankLabel.setTextFill(Color.WHITE);

        matchesLabel = new Label("Partidas: 0 | Victorias: 0");
        matchesLabel.setFont(Font.font("Arial", 18));
        matchesLabel.setTextFill(Color.LIGHTGRAY);

        progressBar = new ProgressBar(0);
        progressBar.setPrefWidth(300);
        progressBar.setStyle("-fx-accent: #00ff00;");

        topPanel.getChildren().addAll(rankLabel, matchesLabel, progressBar);
        return topPanel;
    }

    private VBox createCenterPanel() {
        VBox centerPanel = new VBox(20);
        centerPanel.setAlignment(Pos.TOP_CENTER);
        centerPanel.setPadding(new Insets(20));

        // Lista de escenas
        TitledPane scenesPane = createScenesPane();
        
        // Efectos del escenario actual
        TitledPane effectsPane = createEffectsPane();

        centerPanel.getChildren().addAll(scenesPane, effectsPane);
        return centerPanel;
    }

    private TitledPane createScenesPane() {
        scenesListBox = new VBox(10);
        scenesListBox.setStyle("-fx-background-color: #333333;");
        scenesListBox.setPadding(new Insets(10));

        TitledPane scenesPane = new TitledPane("Escenarios Desbloqueados", scenesListBox);
        scenesPane.setCollapsible(false);
        scenesPane.setStyle("-fx-text-fill: white;");
        return scenesPane;
    }

    private TitledPane createEffectsPane() {
        effectsBox = new VBox(10);
        effectsBox.setStyle("-fx-background-color: #333333;");
        effectsBox.setPadding(new Insets(10));

        TitledPane effectsPane = new TitledPane("Efectos del Escenario", effectsBox);
        effectsPane.setCollapsible(false);
        effectsPane.setStyle("-fx-text-fill: white;");
        return effectsPane;
    }

    private HBox createBottomPanel() {
        HBox bottomPanel = new HBox(20);
        bottomPanel.setAlignment(Pos.CENTER);
        bottomPanel.setPadding(new Insets(20));
        bottomPanel.setStyle("-fx-background-color: #1a1a1a;");

        Button fightButton = new Button("¡Combatir!");
        fightButton.setStyle("-fx-background-color: #ff4444; -fx-text-fill: white;");
        fightButton.setFont(Font.font("Arial", FontWeight.BOLD, 16));
        fightButton.setOnAction(e -> simulateFight());

        bottomPanel.getChildren().add(fightButton);
        return bottomPanel;
    }

    private void simulateFight() {
        currentMatches++;
        // 60% de probabilidad de victoria
        if (Math.random() < 0.6) {
            victories++;
        }

        // Actualizar interfaz
        updatePlayerInfo();
        
        // Simular efectos visuales de combate
        Timeline timeline = new Timeline(
            new KeyFrame(Duration.ZERO, e -> {
                progressBar.setStyle("-fx-accent: #ff0000;");
            }),
            new KeyFrame(Duration.seconds(0.5), e -> {
                progressBar.setStyle("-fx-accent: #00ff00;");
            })
        );
        timeline.play();
    }

    private void updatePlayerInfo() {
        // Actualizar rango
        progressionSystem.updatePlayerRank("player1", victories, currentMatches);
        String rank = progressionSystem.getPlayerRankTitle("player1");
        rankLabel.setText("Rango: " + rank);

        // Actualizar estadísticas
        matchesLabel.setText(String.format("Partidas: %d | Victorias: %d", currentMatches, victories));
        progressBar.setProgress((double) victories / Math.max(1, currentMatches));

        // Actualizar lista de escenarios
        updateScenesList();

        // Actualizar efectos
        updateEffects();
    }

    private void updateScenesList() {
        scenesListBox.getChildren().clear();
        for (String scene : progressionSystem.getUnlockedScenes("player1")) {
            Label sceneLabel = new Label("• " + scene);
            sceneLabel.setTextFill(Color.WHITE);
            scenesListBox.getChildren().add(sceneLabel);
        }
    }

    private void updateEffects() {
        effectsBox.getChildren().clear();
        
        // Mostrar efectos basados en el rango actual
        String[] effects;
        String rank = progressionSystem.getPlayerRankTitle("player1");
        
        switch (rank) {
            case "ROOKIE":
                effects = new String[]{"Gravedad: Normal", "Visibilidad: 100%"};
                break;
            case "VETERAN":
                effects = new String[]{"Gravedad: 90%", "Viento: Moderado", "Visibilidad: 90%"};
                break;
            case "ELITE":
                effects = new String[]{"Gravedad: 80%", "Viento: Fuerte", "Visibilidad: 85%", "Efectos Especiales: Activados"};
                break;
            case "MASTER":
                effects = new String[]{"Gravedad: Variable", "Clima: Dinámico", "Visibilidad: Variable", "Efectos Especiales: Avanzados"};
                break;
            case "LEGENDARY":
                effects = new String[]{"Gravedad: Personalizada", "Clima: Extremo", "Visibilidad: Adaptativa", "Efectos Especiales: Legendarios"};
                break;
            default:
                effects = new String[]{"Sin efectos especiales"};
        }

        for (String effect : effects) {
            Label effectLabel = new Label("⚡ " + effect);
            effectLabel.setTextFill(Color.LIGHTGREEN);
            effectsBox.getChildren().add(effectLabel);
        }
    }

    public static void main(String[] args) {
        launch(args);
    }
}