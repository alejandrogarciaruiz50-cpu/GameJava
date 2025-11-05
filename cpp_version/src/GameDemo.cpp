#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <random>

#include "ProgressionSystem.hpp"
#include "AchievementSystem.hpp"
#include "SaveSystem.hpp"
#include "StatisticsSystem.hpp"

class GameDemo {
public:
    GameDemo() : window(sf::VideoMode(1280, 720), "GameNova - Demo Completa") {
        initialize();
    }

    void run() {
        while (window.isOpen()) {
            float deltaTime = clock.restart().asSeconds();
            processEvents();
            update(deltaTime);
            render();
        }
    }

private:
    sf::RenderWindow window;
    sf::Clock clock;
    sf::Font font;
    
    // Interfaz
    sf::Text statsText;
    sf::Text achievementsText;
    sf::Text progressText;
    sf::Text helpText;
    
    // Jugador
    sf::RectangleShape player;
    float playerSpeed = 200.0f;
    int playerHealth = 100;
    int playerLevel = 1;
    float playerExperience = 0.0f;
    
    // Enemigos
    struct Enemy {
        sf::RectangleShape shape;
        sf::Vector2f velocity;
        int health;
        bool active;
    };
    std::vector<Enemy> enemies;
    float enemySpawnTimer = 0.0f;
    float enemySpawnInterval = 2.0f;
    
    // Proyectiles
    struct Projectile {
        sf::RectangleShape shape;
        sf::Vector2f velocity;
        bool active;
    };
    std::vector<Projectile> projectiles;
    float shootCooldown = 0.0f;
    
    // Efectos
    struct Effect {
        sf::RectangleShape shape;
        float lifetime;
        float maxLifetime;
        bool active;
    };
    std::vector<Effect> effects;
    
    // Sistemas del juego
    ProgressionSystem& progressionSystem = ProgressionSystem::getInstance();
    AchievementSystem& achievementSystem = AchievementSystem::getInstance();
    SaveSystem& saveSystem = SaveSystem::getInstance();
    StatisticsSystem& statsSystem = StatisticsSystem::getInstance();

    void initialize() {
        // Cargar fuente
        if (!font.loadFromFile("resources/fonts/arial.ttf")) {
            std::cout << "Error cargando la fuente" << std::endl;
        }

        // Configurar textos
        setupText(statsText, "Estadísticas", 20, 20);
        setupText(achievementsText, "Logros", 20, 300);
        setupText(progressText, "Progresión", 700, 20);
        setupText(helpText, "Controles:\nFlechas: Mover\nEspacio: Disparar\nE: Subir nivel\nS: Guardar\nL: Cargar\nESC: Salir", 700, 300);

        // Configurar jugador
        player.setSize(sf::Vector2f(32, 32));
        player.setFillColor(sf::Color::Green);
        player.setPosition(window.getSize().x / 2, window.getSize().y / 2);

        // Inicializar sistemas
        initializeProgressionSystem();
        initializeAchievementSystem();
        initializeStatisticsSystem();
        initializeSaveSystem();

        // Configurar la ventana
        window.setFramerateLimit(60);
    }

    void setupText(sf::Text& text, const std::string& string, float x, float y) {
        text.setFont(font);
        text.setString(string);
        text.setCharacterSize(24);
        text.setFillColor(sf::Color::White);
        text.setPosition(x, y);
    }

    void initializeProgressionSystem() {
        // Configurar niveles
        for (int i = 1; i <= 10; ++i) {
            ProgressionSystem::LevelData levelData;
            levelData.level = i;
            levelData.experienceRequired = i * 1000.0f;
            levelData.rewards["health"] = i * 10.0f;
            levelData.rewards["damage"] = i * 5.0f;
            levelData.onLevelUp = [this]() {
                playerHealth += 10;
                achievementSystem.updateProgress("level_milestone", 1.0f);
            };
            progressionSystem.setLevelData(i, levelData);
        }

        // Configurar atributos
        ProgressionSystem::Attribute healthAttr;
        healthAttr.name = "Salud";
        healthAttr.baseValue = 100.0f;
        healthAttr.currentValue = 100.0f;
        healthAttr.minValue = 0.0f;
        healthAttr.maxValue = 1000.0f;
        healthAttr.growthRate = 10.0f;
        progressionSystem.addAttribute("health", healthAttr);

        // Configurar habilidades
        ProgressionSystem::SkillNode rapidFire;
        rapidFire.id = "rapid_fire";
        rapidFire.name = "Disparo Rápido";
        rapidFire.description = "Reduce el tiempo entre disparos";
        rapidFire.requiredLevel = 3;
        progressionSystem.addSkillNode(rapidFire);
    }

    void initializeAchievementSystem() {
        // Logro de primera muerte
        AchievementSystem::Achievement firstKill;
        firstKill.id = "first_kill";
        firstKill.name = "Primera Victoria";
        firstKill.description = "Derrota a tu primer enemigo";
        firstKill.rarity = AchievementSystem::Rarity::Common;
        firstKill.progress = {0, 1, false, false};
        achievementSystem.registerAchievement(firstKill);

        // Logro de nivel
        AchievementSystem::Achievement levelMilestone;
        levelMilestone.id = "level_milestone";
        levelMilestone.name = "¡Subiendo de Nivel!";
        levelMilestone.description = "Alcanza el nivel 5";
        levelMilestone.rarity = AchievementSystem::Rarity::Uncommon;
        levelMilestone.progress = {0, 5, false, false};
        achievementSystem.registerAchievement(levelMilestone);

        // Logro de maestría
        AchievementSystem::Achievement killMaster;
        killMaster.id = "kill_master";
        killMaster.name = "Maestro del Combate";
        killMaster.description = "Derrota 50 enemigos";
        killMaster.rarity = AchievementSystem::Rarity::Rare;
        killMaster.progress = {0, 50, false, false};
        achievementSystem.registerAchievement(killMaster);
    }

    void initializeStatisticsSystem() {
        // Estadísticas de combate
        StatisticsSystem::StatDefinition killsStat;
        killsStat.id = "kills";
        killsStat.name = "Enemigos Derrotados";
        killsStat.type = StatisticsSystem::StatType::Integer;
        killsStat.category = "Combate";
        killsStat.tracked = true;
        killsStat.displayed = true;
        statsSystem.registerStat(killsStat);

        // Estadísticas de precisión
        StatisticsSystem::StatDefinition accuracyStat;
        accuracyStat.id = "accuracy";
        accuracyStat.name = "Precisión";
        accuracyStat.type = StatisticsSystem::StatType::Percentage;
        accuracyStat.category = "Combate";
        accuracyStat.tracked = true;
        accuracyStat.displayed = true;
        statsSystem.registerStat(accuracyStat);

        // Tiempo de juego
        StatisticsSystem::StatDefinition playTimeStat;
        playTimeStat.id = "play_time";
        playTimeStat.name = "Tiempo de Juego";
        playTimeStat.type = StatisticsSystem::StatType::Time;
        playTimeStat.category = "General";
        playTimeStat.tracked = true;
        playTimeStat.displayed = true;
        statsSystem.registerStat(playTimeStat);
    }

    void initializeSaveSystem() {
        saveSystem.initialize("saves");
        saveSystem.setAutosaveInterval(std::chrono::minutes(5));
        saveSystem.setMaxQuicksaves(3);
        saveSystem.setMaxAutosaves(3);
    }

    void processEvents() {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            else if (event.type == sf::Event::KeyPressed) {
                handleKeyPress(event.key.code);
            }
        }

        // Movimiento continuo del jugador
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
            player.move(-playerSpeed * clock.getElapsedTime().asSeconds(), 0);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            player.move(playerSpeed * clock.getElapsedTime().asSeconds(), 0);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
            player.move(0, -playerSpeed * clock.getElapsedTime().asSeconds());
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
            player.move(0, playerSpeed * clock.getElapsedTime().asSeconds());
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
            shoot();
        }
    }

    void handleKeyPress(sf::Keyboard::Key key) {
        switch (key) {
            case sf::Keyboard::E:
                progressionSystem.addExperience(100.0f);
                break;
            case sf::Keyboard::S:
                saveGame();
                break;
            case sf::Keyboard::L:
                loadGame();
                break;
            case sf::Keyboard::Escape:
                window.close();
                break;
            default:
                break;
        }
    }

    void update(float deltaTime) {
        // Actualizar temporizadores
        shootCooldown -= deltaTime;
        enemySpawnTimer += deltaTime;

        // Generar enemigos
        if (enemySpawnTimer >= enemySpawnInterval) {
            spawnEnemy();
            enemySpawnTimer = 0;
        }

        // Actualizar proyectiles
        updateProjectiles(deltaTime);

        // Actualizar enemigos
        updateEnemies(deltaTime);

        // Actualizar efectos
        updateEffects(deltaTime);

        // Actualizar estadísticas
        statsSystem.updateTimeStat("play_time");

        // Comprobar colisiones
        checkCollisions();

        // Mantener al jugador dentro de la pantalla
        keepInBounds(player);

        // Actualizar textos de interfaz
        updateStatsText();
        updateAchievementsText();
        updateProgressText();
    }

    void updateProjectiles(float deltaTime) {
        for (auto& projectile : projectiles) {
            if (projectile.active) {
                projectile.shape.move(projectile.velocity * deltaTime);
                
                // Desactivar proyectiles fuera de la pantalla
                if (!isInScreen(projectile.shape)) {
                    projectile.active = false;
                }
            }
        }
    }

    void updateEnemies(float deltaTime) {
        for (auto& enemy : enemies) {
            if (enemy.active) {
                // Mover hacia el jugador
                sf::Vector2f direction = player.getPosition() - enemy.shape.getPosition();
                float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
                if (length > 0) {
                    direction /= length;
                    enemy.velocity = direction * 100.0f;
                    enemy.shape.move(enemy.velocity * deltaTime);
                }
            }
        }
    }

    void updateEffects(float deltaTime) {
        for (auto& effect : effects) {
            if (effect.active) {
                effect.lifetime -= deltaTime;
                if (effect.lifetime <= 0) {
                    effect.active = false;
                } else {
                    float alpha = (effect.lifetime / effect.maxLifetime) * 255;
                    sf::Color color = effect.shape.getFillColor();
                    color.a = static_cast<sf::Uint8>(alpha);
                    effect.shape.setFillColor(color);
                }
            }
        }
    }

    void shoot() {
        if (shootCooldown <= 0) {
            Projectile projectile;
            projectile.shape.setSize(sf::Vector2f(10, 10));
            projectile.shape.setFillColor(sf::Color::Yellow);
            projectile.shape.setPosition(
                player.getPosition().x + player.getSize().x/2,
                player.getPosition().y + player.getSize().y/2
            );
            
            // Dirección del mouse
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            sf::Vector2f direction(
                mousePos.x - projectile.shape.getPosition().x,
                mousePos.y - projectile.shape.getPosition().y
            );
            
            float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
            if (length > 0) {
                direction /= length;
                projectile.velocity = direction * 400.0f;
            }
            
            projectile.active = true;
            projectiles.push_back(projectile);
            
            // Cooldown basado en nivel
            shootCooldown = progressionSystem.hasSkillNode("rapid_fire") ? 0.2f : 0.5f;
        }
    }

    void spawnEnemy() {
        Enemy enemy;
        enemy.shape.setSize(sf::Vector2f(32, 32));
        enemy.shape.setFillColor(sf::Color::Red);
        
        // Posición aleatoria en los bordes
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> side(0, 3);
        std::uniform_real_distribution<float> posX(0, window.getSize().x);
        std::uniform_real_distribution<float> posY(0, window.getSize().y);
        
        switch(side(gen)) {
            case 0: // Arriba
                enemy.shape.setPosition(posX(gen), -32);
                break;
            case 1: // Derecha
                enemy.shape.setPosition(window.getSize().x + 32, posY(gen));
                break;
            case 2: // Abajo
                enemy.shape.setPosition(posX(gen), window.getSize().y + 32);
                break;
            case 3: // Izquierda
                enemy.shape.setPosition(-32, posY(gen));
                break;
        }
        
        enemy.health = 100;
        enemy.active = true;
        enemies.push_back(enemy);
    }

    void createEffect(const sf::Vector2f& position, const sf::Color& color) {
        Effect effect;
        effect.shape.setSize(sf::Vector2f(20, 20));
        effect.shape.setFillColor(color);
        effect.shape.setPosition(position);
        effect.lifetime = 0.5f;
        effect.maxLifetime = 0.5f;
        effect.active = true;
        effects.push_back(effect);
    }

    void checkCollisions() {
        // Proyectiles vs Enemigos
        for (auto& projectile : projectiles) {
            if (!projectile.active) continue;
            
            for (auto& enemy : enemies) {
                if (!enemy.active) continue;
                
                if (projectile.shape.getGlobalBounds().intersects(enemy.shape.getGlobalBounds())) {
                    enemy.health -= 50;
                    projectile.active = false;
                    
                    // Efecto de impacto
                    createEffect(projectile.shape.getPosition(), sf::Color::Yellow);
                    
                    if (enemy.health <= 0) {
                        enemy.active = false;
                        createEffect(enemy.shape.getPosition(), sf::Color::Red);
                        
                        // Actualizar sistemas
                        statsSystem.incrementStat("kills");
                        achievementSystem.updateProgress("first_kill", 1.0f);
                        achievementSystem.updateProgress("kill_master", 1.0f);
                        progressionSystem.addExperience(50.0f);
                    }
                }
            }
        }
        
        // Enemigos vs Jugador
        for (const auto& enemy : enemies) {
            if (!enemy.active) continue;
            
            if (player.getGlobalBounds().intersects(enemy.shape.getGlobalBounds())) {
                playerHealth -= 10;
                createEffect(player.getPosition(), sf::Color::Red);
                
                if (playerHealth <= 0) {
                    // Game Over
                    window.close();
                }
            }
        }
    }

    void keepInBounds(sf::RectangleShape& shape) {
        sf::Vector2f pos = shape.getPosition();
        sf::Vector2f size = shape.getSize();
        
        if (pos.x < 0) pos.x = 0;
        if (pos.y < 0) pos.y = 0;
        if (pos.x + size.x > window.getSize().x) pos.x = window.getSize().x - size.x;
        if (pos.y + size.y > window.getSize().y) pos.y = window.getSize().y - size.y;
        
        shape.setPosition(pos);
    }

    bool isInScreen(const sf::RectangleShape& shape) {
        sf::Vector2f pos = shape.getPosition();
        sf::Vector2f size = shape.getSize();
        
        return pos.x + size.x >= 0 && pos.x <= window.getSize().x &&
               pos.y + size.y >= 0 && pos.y <= window.getSize().y;
    }

    void updateStatsText() {
        std::string stats = "Estadísticas:\n\n";
        auto formattedStats = statsSystem.getAllFormattedStats();
        for (const auto& [id, value] : formattedStats) {
            stats += value + "\n";
        }
        stats += "\nSalud: " + std::to_string(playerHealth);
        statsText.setString(stats);
    }

    void updateAchievementsText() {
        std::string achievements = "Logros:\n\n";
        auto allAchievements = achievementSystem.getAllAchievements();
        for (const auto* achievement : allAchievements) {
            achievements += achievement->name + "\n";
            if (achievement->progress.completed) {
                achievements += "¡Completado!\n";
            } else {
                achievements += "Progreso: " + std::to_string(static_cast<int>(achievement->progress.current)) + 
                              "/" + std::to_string(static_cast<int>(achievement->progress.target)) + "\n";
            }
            achievements += "\n";
        }
        achievementsText.setString(achievements);
    }

    void updateProgressText() {
        std::string progress = "Progresión:\n\n";
        progress += "Nivel: " + std::to_string(progressionSystem.getCurrentLevel()) + "\n";
        progress += "Experiencia: " + std::to_string(static_cast<int>(progressionSystem.getCurrentExperience())) + "\n";
        progress += "Próximo nivel: " + std::to_string(static_cast<int>(progressionSystem.getExperienceToNextLevel())) + "\n\n";
        
        // Mostrar habilidades
        progress += "Habilidades:\n";
        auto skills = progressionSystem.getUnlockedSkills();
        for (const auto* skill : skills) {
            progress += "- " + skill->name + "\n";
        }
        
        progressText.setString(progress);
    }

    void saveGame() {
        // Registrar datos del jugador
        saveSystem.registerGameState("playerHealth", std::to_string(playerHealth));
        saveSystem.registerGameState("playerX", std::to_string(player.getPosition().x));
        saveSystem.registerGameState("playerY", std::to_string(player.getPosition().y));
        
        // Guardar el juego
        if (saveSystem.quicksave()) {
            std::cout << "Juego guardado con éxito" << std::endl;
        } else {
            std::cout << "Error al guardar el juego" << std::endl;
        }
    }

    void loadGame() {
        if (saveSystem.quickload()) {
            // Restaurar datos del jugador
            playerHealth = std::stoi(saveSystem.getCurrentGameState("playerHealth"));
            float x = std::stof(saveSystem.getCurrentGameState("playerX"));
            float y = std::stof(saveSystem.getCurrentGameState("playerY"));
            player.setPosition(x, y);
            
            std::cout << "Juego cargado con éxito" << std::endl;
        } else {
            std::cout << "Error al cargar el juego" << std::endl;
        }
    }

    void render() {
        window.clear(sf::Color(30, 30, 30));
        
        // Renderizar efectos
        for (const auto& effect : effects) {
            if (effect.active) {
                window.draw(effect.shape);
            }
        }
        
        // Renderizar proyectiles
        for (const auto& projectile : projectiles) {
            if (projectile.active) {
                window.draw(projectile.shape);
            }
        }
        
        // Renderizar enemigos
        for (const auto& enemy : enemies) {
            if (enemy.active) {
                window.draw(enemy.shape);
            }
        }
        
        // Renderizar jugador
        window.draw(player);
        
        // Renderizar interfaz
        window.draw(statsText);
        window.draw(achievementsText);
        window.draw(progressText);
        window.draw(helpText);
        
        window.display();
    }
};

int main() {
    try {
        GameDemo game;
        game.run();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}