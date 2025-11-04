import javafx.application.Application;
import javafx.scene.Scene;
import javafx.scene.canvas.Canvas;
import javafx.scene.canvas.GraphicsContext;
import javafx.scene.control.Button;
import javafx.scene.control.Label;
import javafx.scene.image.Image;
import javafx.scene.layout.BorderPane;
import javafx.scene.layout.HBox;
import javafx.scene.layout.VBox;
import javafx.stage.Stage;
import javafx.animation.AnimationTimer;
import javafx.geometry.Insets;
import javafx.scene.paint.Color;

public class GameGUI extends Application {
    private static final int CELL_SIZE = 80;
    private static final int CANVAS_WIDTH = 8 * CELL_SIZE;
    private static final int CANVAS_HEIGHT = 6 * CELL_SIZE;
    
    private app gameLogic;
    private Canvas gameCanvas;
    private GraphicsContext gc;
    private Label currencyLabel;
    private Label levelLabel;
    
    // Unit selection buttons
    private Button selectedUnitButton = null;
    private app.UnitType selectedUnitType = null;

    @Override
    public void start(Stage primaryStage) {
        gameLogic = new app();
        
        BorderPane root = new BorderPane();
        root.setStyle("-fx-background-color: #1a1a1a;"); // Dark theme
        
        // Game canvas
        gameCanvas = new Canvas(CANVAS_WIDTH, CANVAS_HEIGHT);
        gc = gameCanvas.getGraphicsContext2D();
        
        // Top HUD
        HBox topHUD = createTopHUD();
        
        // Side unit selection panel
        VBox unitPanel = createUnitPanel();
        
        // Add mouse click handler for unit placement
        gameCanvas.setOnMouseClicked(e -> {
            if (selectedUnitType != null) {
                int col = (int) (e.getX() / CELL_SIZE);
                int row = (int) (e.getY() / CELL_SIZE);
                if (gameLogic.placeUnit(selectedUnitType, row, col)) {
                    updateCurrencyDisplay();
                }
            }
        });
        
        root.setTop(topHUD);
        root.setCenter(gameCanvas);
        root.setRight(unitPanel);
        
        Scene scene = new Scene(root);
        primaryStage.setTitle("K-Manga Defense");
        primaryStage.setScene(scene);
        primaryStage.show();
        
        // Game loop
        new AnimationTimer() {
            @Override
            public void handle(long now) {
                updateGame();
                renderGame();
            }
        }.start();
    }
    
    private HBox createTopHUD() {
        HBox hud = new HBox(20);
        hud.setPadding(new Insets(10));
        hud.setStyle("-fx-background-color: #2a2a2a;");
        
        currencyLabel = new Label("Currency: 1000");
        currencyLabel.setStyle("-fx-text-fill: #ffd700; -fx-font-size: 18px;");
        
        levelLabel = new Label("Level: 1");
        levelLabel.setStyle("-fx-text-fill: #00ff00; -fx-font-size: 18px;");
        
        hud.getChildren().addAll(currencyLabel, levelLabel);
        return hud;
    }
    
    private VBox createUnitPanel() {
        VBox panel = new VBox(10);
        panel.setPadding(new Insets(10));
        panel.setStyle("-fx-background-color: #2a2a2a;");
        
        // Create unit selection buttons with manga-style design
        for (app.UnitType type : app.UnitType.values()) {
            Button unitButton = createUnitButton(type);
            panel.getChildren().add(unitButton);
        }
        
        return panel;
    }
    
    private Button createUnitButton(app.UnitType type) {
        Button button = new Button(type.toString());
        button.setPrefWidth(150);
        button.setStyle(
            "-fx-background-color: #3a3a3a;" +
            "-fx-text-fill: white;" +
            "-fx-font-size: 14px;" +
            "-fx-padding: 10px;" +
            "-fx-border-color: #gold;" +
            "-fx-border-width: 2px;" +
            "-fx-border-radius: 5px;"
        );
        
        button.setOnAction(e -> {
            if (selectedUnitButton != null) {
                selectedUnitButton.setStyle(button.getStyle());
            }
            selectedUnitButton = button;
            selectedUnitType = type;
            button.setStyle(button.getStyle() + "-fx-background-color: #5a5a5a;");
        });
        
        return button;
    }
    
    private void updateGame() {
        gameLogic.updateGame();
        updateCurrencyDisplay();
    }
    
    private void updateCurrencyDisplay() {
        currencyLabel.setText("Currency: " + gameLogic.getCurrency());
    }
    
    private void renderGame() {
        gc.clearRect(0, 0, CANVAS_WIDTH, CANVAS_HEIGHT);
        
        // Draw grid
        gc.setStroke(Color.DARKGRAY);
        for (int i = 0; i <= CANVAS_WIDTH; i += CELL_SIZE) {
            gc.strokeLine(i, 0, i, CANVAS_HEIGHT);
        }
        for (int i = 0; i <= CANVAS_HEIGHT; i += CELL_SIZE) {
            gc.strokeLine(0, i, CANVAS_WIDTH, i);
        }
        
        // Draw units
        for (int row = 0; row < 6; row++) {
            for (int col = 0; col < 8; col++) {
                app.Unit unit = gameLogic.getUnitAt(row, col);
                if (unit != null) {
                    drawUnit(unit, row, col);
                }
            }
        }
        
        // Draw enemies
        for (app.Enemy enemy : gameLogic.getEnemies()) {
            drawEnemy(enemy);
        }
    }
    
    private void drawUnit(app.Unit unit, int row, int col) {
        gc.setFill(getUnitColor(unit.getType()));
        gc.fillRect(col * CELL_SIZE + 5, row * CELL_SIZE + 5, 
                   CELL_SIZE - 10, CELL_SIZE - 10);
    }
    
    private void drawEnemy(app.Enemy enemy) {
        gc.setFill(Color.RED);
        int x = (int) ((enemy.getPosition() / 100.0) * CELL_SIZE);
        gc.fillOval(x - 10, CANVAS_HEIGHT / 2 - 10, 20, 20);
    }
    
    private Color getUnitColor(app.UnitType type) {
        switch (type) {
            case BASIC_SOLDIER: return Color.BLUE;
            case SNIPER: return Color.GREEN;
            case TANK: return Color.PURPLE;
            case HELICOPTER: return Color.ORANGE;
            case JET_FIGHTER: return Color.CYAN;
            default: return Color.GRAY;
        }
    }
    
    public static void main(String[] args) {
        launch(args);
    }
}