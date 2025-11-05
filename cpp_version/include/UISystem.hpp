#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <string>
#include <functional>
#include <unordered_map>

class UIElement {
public:
    UIElement();
    virtual ~UIElement() = default;

    // Core functions
    virtual void handleEvent(const sf::Event& event) = 0;
    virtual void update(float deltaTime) = 0;
    virtual void draw(sf::RenderTarget& target) const = 0;

    // Transform functions
    void setPosition(const sf::Vector2f& pos);
    void setSize(const sf::Vector2f& size);
    void setScale(const sf::Vector2f& scale);
    void setRotation(float angle);

    const sf::Vector2f& getPosition() const { return position; }
    const sf::Vector2f& getSize() const { return size; }
    const sf::Vector2f& getScale() const { return scale; }
    float getRotation() const { return rotation; }

    // Hierarchy
    void addChild(std::shared_ptr<UIElement> child);
    void removeChild(UIElement* child);
    void clearChildren();
    
    void setParent(UIElement* parent) { this->parent = parent; }
    UIElement* getParent() const { return parent; }

    // State
    void setVisible(bool visible) { isVisible = visible; }
    bool getVisible() const { return isVisible; }
    
    void setEnabled(bool enabled) { isEnabled = enabled; }
    bool getEnabled() const { return isEnabled; }

    // Events
    void setOnClickCallback(std::function<void()> callback) { onClick = callback; }
    void setOnHoverCallback(std::function<void(bool)> callback) { onHover = callback; }

protected:
    virtual void updateTransform();
    bool isMouseOver(const sf::Vector2f& mousePos) const;

    sf::Vector2f position;
    sf::Vector2f size;
    sf::Vector2f scale;
    float rotation;
    
    sf::Transform transform;
    sf::FloatRect bounds;

    bool isVisible;
    bool isEnabled;
    bool isHovered;
    
    UIElement* parent;
    std::vector<std::shared_ptr<UIElement>> children;
    
    std::function<void()> onClick;
    std::function<void(bool)> onHover;
};

class Button : public UIElement {
public:
    Button();
    explicit Button(const std::string& text);

    void setText(const std::string& text);
    void setTextColor(const sf::Color& color);
    void setBackgroundColor(const sf::Color& color);
    void setHoverColor(const sf::Color& color);
    void setFont(const sf::Font& font);
    void setCharacterSize(unsigned int size);

    void handleEvent(const sf::Event& event) override;
    void update(float deltaTime) override;
    void draw(sf::RenderTarget& target) const override;

private:
    sf::Text text;
    sf::RectangleShape background;
    sf::Color normalColor;
    sf::Color hoverColor;
};

class Panel : public UIElement {
public:
    Panel();

    void setBackgroundColor(const sf::Color& color);
    void setOutlineColor(const sf::Color& color);
    void setOutlineThickness(float thickness);

    void handleEvent(const sf::Event& event) override;
    void update(float deltaTime) override;
    void draw(sf::RenderTarget& target) const override;

private:
    sf::RectangleShape background;
};

class Label : public UIElement {
public:
    Label();
    explicit Label(const std::string& text);

    void setText(const std::string& text);
    void setTextColor(const sf::Color& color);
    void setFont(const sf::Font& font);
    void setCharacterSize(unsigned int size);
    void setAlignment(sf::Text::Style alignment);

    void handleEvent(const sf::Event& event) override;
    void update(float deltaTime) override;
    void draw(sf::RenderTarget& target) const override;

private:
    sf::Text text;
};

class UISystem {
public:
    static UISystem& getInstance() {
        static UISystem instance;
        return instance;
    }

    // Core functions
    void handleEvent(const sf::Event& event);
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);

    // UI Elements management
    template<typename T, typename... Args>
    T* createElement(const std::string& name, Args&&... args) {
        auto element = std::make_shared<T>(std::forward<Args>(args)...);
        elements[name] = element;
        return static_cast<T*>(element.get());
    }

    UIElement* getElement(const std::string& name);
    void removeElement(const std::string& name);
    void clearElements();

    // Resource management
    void loadFont(const std::string& name, const std::string& filename);
    sf::Font* getFont(const std::string& name);

private:
    UISystem() = default;
    UISystem(const UISystem&) = delete;
    UISystem& operator=(const UISystem&) = delete;

    std::unordered_map<std::string, std::shared_ptr<UIElement>> elements;
    std::unordered_map<std::string, std::unique_ptr<sf::Font>> fonts;
};