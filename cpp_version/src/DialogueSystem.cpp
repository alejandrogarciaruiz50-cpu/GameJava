#include "DialogueSystem.hpp"
#include <stdexcept>
#include <cmath>

DialogueSystem::DialogueSystem(sf::RenderWindow& window)
    : window(window)
    , currentDialogue(nullptr)
    , currentIndex(0)
    , active(false)
    , waitingForChoice(false)
    , textRevealProgress(0)
    , textRevealSpeed(30.0f) // characters per second
{
    // Set up default visual style
    background.setFillColor(sf::Color(0, 0, 0, 200));
    border.setFillColor(sf::Color::Transparent);
    border.setOutlineColor(sf::Color::White);
    border.setOutlineThickness(2.0f);
    
    characterNameText.setFillColor(sf::Color::Yellow);
    dialogueText.setFillColor(sf::Color::White);
    
    // Default size and position
    setSize(sf::Vector2f(800, 200));
    setPosition(sf::Vector2f(0, 400));
}

void DialogueSystem::loadDialogue(const std::string& id, const std::vector<DialogueEntry>& entries) {
    dialogues[id] = entries;
}

void DialogueSystem::startDialogue(const std::string& id) {
    auto it = dialogues.find(id);
    if (it == dialogues.end()) {
        throw std::runtime_error("Dialogue not found: " + id);
    }
    
    currentDialogue = &it->second;
    currentIndex = 0;
    active = true;
    waitingForChoice = false;
    textRevealProgress = 0;
    
    if (!currentDialogue->empty()) {
        const auto& entry = (*currentDialogue)[currentIndex];
        characterNameText.setString(entry.characterName);
        dialogueText.setString("");
        
        if (!entry.portrait.empty()) {
            loadPortrait(entry.portrait);
        }
    }
}

void DialogueSystem::next() {
    if (!active || !currentDialogue) return;
    
    if (textRevealProgress < dialogueText.getString().getSize()) {
        // Show all text immediately
        textRevealProgress = dialogueText.getString().getSize();
        return;
    }
    
    if (waitingForChoice) return;
    
    currentIndex++;
    if (currentIndex >= currentDialogue->size()) {
        active = false;
        return;
    }
    
    const auto& entry = (*currentDialogue)[currentIndex];
    characterNameText.setString(entry.characterName);
    dialogueText.setString(entry.text);
    textRevealProgress = 0;
    
    if (!entry.portrait.empty()) {
        loadPortrait(entry.portrait);
    }
    
    waitingForChoice = !entry.choices.empty();
    if (waitingForChoice) {
        choiceTexts.clear();
        for (const auto& choice : entry.choices) {
            sf::Text choiceText;
            choiceText.setFont(font);
            choiceText.setString(choice);
            choiceText.setFillColor(sf::Color::White);
            choiceText.setCharacterSize(20);
            choiceTexts.push_back(choiceText);
        }
        layoutElements();
    }
}

void DialogueSystem::choose(size_t choiceIndex) {
    if (!waitingForChoice || !currentDialogue) return;
    
    const auto& entry = (*currentDialogue)[currentIndex];
    if (choiceIndex < entry.choices.size()) {
        if (entry.onChoice) {
            entry.onChoice(choiceIndex);
        }
        waitingForChoice = false;
        next();
    }
}

bool DialogueSystem::hasChoices() const {
    if (!currentDialogue || currentIndex >= currentDialogue->size()) return false;
    return !(*currentDialogue)[currentIndex].choices.empty();
}

void DialogueSystem::setPosition(const sf::Vector2f& pos) {
    background.setPosition(pos);
    border.setPosition(pos);
    layoutElements();
}

void DialogueSystem::setSize(const sf::Vector2f& size) {
    background.setSize(size);
    border.setSize(size);
    layoutElements();
}

void DialogueSystem::setFont(const std::string& fontPath) {
    if (!font.loadFromFile(fontPath)) {
        throw std::runtime_error("Failed to load font: " + fontPath);
    }
    characterNameText.setFont(font);
    dialogueText.setFont(font);
    layoutElements();
}

void DialogueSystem::setTextColor(const sf::Color& color) {
    dialogueText.setFillColor(color);
}

void DialogueSystem::setBackgroundColor(const sf::Color& color) {
    background.setFillColor(color);
}

void DialogueSystem::setBorderColor(const sf::Color& color) {
    border.setOutlineColor(color);
}

void DialogueSystem::update(float deltaTime) {
    if (!active || waitingForChoice) return;
    updateTextReveal(deltaTime);
}

void DialogueSystem::draw() {
    if (!active) return;
    
    window.draw(background);
    window.draw(border);
    window.draw(portraitSprite);
    window.draw(characterNameText);
    
    // Draw partially revealed text
    sf::String fullText = dialogueText.getString();
    size_t revealLength = static_cast<size_t>(std::min(textRevealProgress, 
                                                      static_cast<float>(fullText.getSize())));
    dialogueText.setString(fullText.substring(0, revealLength));
    window.draw(dialogueText);
    dialogueText.setString(fullText); // Restore full text
    
    if (waitingForChoice) {
        drawChoices();
    }
}

void DialogueSystem::updateTextReveal(float deltaTime) {
    if (!currentDialogue) return;
    
    const auto& entry = (*currentDialogue)[currentIndex];
    textRevealProgress += textRevealSpeed * deltaTime;
}

void DialogueSystem::layoutElements() {
    sf::Vector2f pos = background.getPosition();
    sf::Vector2f size = background.getSize();
    float padding = 10.0f;
    
    // Position character name
    characterNameText.setPosition(pos.x + padding, pos.y + padding);
    
    // Position portrait if exists
    float textStartX = pos.x + padding;
    if (portraitSprite.getTexture()) {
        float portraitSize = size.y - 2 * padding;
        portraitSprite.setPosition(pos.x + padding, pos.y + padding);
        portraitSprite.setScale(portraitSize / portraitSprite.getTexture()->getSize().x,
                              portraitSize / portraitSprite.getTexture()->getSize().y);
        textStartX = pos.x + portraitSize + 2 * padding;
    }
    
    // Position dialogue text
    dialogueText.setPosition(textStartX, pos.y + padding + 30.0f);
    
    // Position choices if any
    float choiceY = pos.y + size.y - padding - 30.0f;
    for (auto& choiceText : choiceTexts) {
        choiceText.setPosition(textStartX, choiceY);
        choiceY -= 25.0f;
    }
}

void DialogueSystem::drawChoices() {
    for (const auto& choiceText : choiceTexts) {
        window.draw(choiceText);
    }
}

void DialogueSystem::loadPortrait(const std::string& path) {
    auto it = portraits.find(path);
    if (it == portraits.end()) {
        sf::Texture texture;
        if (!texture.loadFromFile(path)) {
            throw std::runtime_error("Failed to load portrait: " + path);
        }
        portraits[path] = texture;
        it = portraits.find(path);
    }
    portraitSprite.setTexture(it->second);
}