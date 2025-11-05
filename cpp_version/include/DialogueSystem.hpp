#ifndef DIALOGUE_SYSTEM_HPP
#define DIALOGUE_SYSTEM_HPP

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <functional>
#include <memory>
#include <map>

class DialogueSystem {
public:
    struct DialogueEntry {
        std::string characterName;
        std::string text;
        std::string portrait;
        std::vector<std::string> choices;
        std::function<void(size_t)> onChoice;
    };

    DialogueSystem(sf::RenderWindow& window);
    
    // Dialogue Management
    void loadDialogue(const std::string& id, const std::vector<DialogueEntry>& entries);
    void startDialogue(const std::string& id);
    void next();
    void choose(size_t choiceIndex);
    
    // State Management
    bool isActive() const { return active; }
    bool hasChoices() const;
    bool isWaitingForChoice() const { return waitingForChoice; }
    
    // Customization
    void setPosition(const sf::Vector2f& pos);
    void setSize(const sf::Vector2f& size);
    void setFont(const std::string& fontPath);
    void setTextColor(const sf::Color& color);
    void setBackgroundColor(const sf::Color& color);
    void setBorderColor(const sf::Color& color);
    
    // Rendering
    void update(float deltaTime);
    void draw();

private:
    sf::RenderWindow& window;
    
    // Visual Elements
    sf::RectangleShape background;
    sf::RectangleShape border;
    sf::Text characterNameText;
    sf::Text dialogueText;
    std::vector<sf::Text> choiceTexts;
    
    // Resources
    sf::Font font;
    std::map<std::string, sf::Texture> portraits;
    sf::Sprite portraitSprite;
    
    // Dialogue Data
    std::map<std::string, std::vector<DialogueEntry>> dialogues;
    std::vector<DialogueEntry>* currentDialogue;
    size_t currentIndex;
    
    // State
    bool active;
    bool waitingForChoice;
    float textRevealProgress;
    float textRevealSpeed;
    
    // Helper Functions
    void updateTextReveal(float deltaTime);
    void layoutElements();
    void drawChoices();
    void loadPortrait(const std::string& path);
};

#endif // DIALOGUE_SYSTEM_HPP