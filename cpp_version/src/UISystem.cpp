#include "UISystem.hpp"
#include <algorithm>

// UIElement Implementation
UIElement::UIElement()
    : position(0, 0)
    , size(0, 0)
    , scale(1, 1)
    , rotation(0)
    , isVisible(true)
    , isEnabled(true)
    , isHovered(false)
    , parent(nullptr)
{}

void UIElement::setPosition(const sf::Vector2f& pos) {
    position = pos;
    updateTransform();
}

void UIElement::setSize(const sf::Vector2f& newSize) {
    size = newSize;
    updateTransform();
}

void UIElement::setScale(const sf::Vector2f& newScale) {
    scale = newScale;
    updateTransform();
}

void UIElement::setRotation(float angle) {
    rotation = angle;
    updateTransform();
}

void UIElement::addChild(std::shared_ptr<UIElement> child) {
    child->setParent(this);
    children.push_back(child);
}

void UIElement::removeChild(UIElement* child) {
    children.erase(
        std::remove_if(children.begin(), children.end(),
            [child](const auto& ptr) { return ptr.get() == child; }),
        children.end()
    );
}

void UIElement::clearChildren() {
    children.clear();
}

void UIElement::updateTransform() {
    transform = sf::Transform::Identity;
    transform.translate(position);
    transform.rotate(rotation);
    transform.scale(scale);

    bounds = sf::FloatRect(position, size);
    if (parent) {
        transform = parent->transform * transform;
    }

    // Update children
    for (auto& child : children) {
        child->updateTransform();
    }
}

bool UIElement::isMouseOver(const sf::Vector2f& mousePos) const {
    return bounds.contains(mousePos);
}

// Button Implementation
Button::Button()
    : UIElement()
{
    background.setFillColor(sf::Color::White);
    normalColor = sf::Color::White;
    hoverColor = sf::Color(200, 200, 200);
}

Button::Button(const std::string& buttonText)
    : Button()
{
    setText(buttonText);
}

void Button::setText(const std::string& buttonText) {
    text.setString(buttonText);
    // Center text
    sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin(textBounds.width / 2, textBounds.height / 2);
    text.setPosition(position + size / 2.f);
}

void Button::setTextColor(const sf::Color& color) {
    text.setFillColor(color);
}

void Button::setBackgroundColor(const sf::Color& color) {
    normalColor = color;
    background.setFillColor(color);
}

void Button::setHoverColor(const sf::Color& color) {
    hoverColor = color;
}

void Button::setFont(const sf::Font& font) {
    text.setFont(font);
    setText(text.getString()); // Recenter text
}

void Button::setCharacterSize(unsigned int size) {
    text.setCharacterSize(size);
    setText(text.getString()); // Recenter text
}

void Button::handleEvent(const sf::Event& event) {
    if (!isEnabled || !isVisible) return;

    if (event.type == sf::Event::MouseMoved) {
        sf::Vector2f mousePos(event.mouseMove.x, event.mouseMove.y);
        bool wasHovered = isHovered;
        isHovered = isMouseOver(mousePos);
        
        if (isHovered != wasHovered) {
            background.setFillColor(isHovered ? hoverColor : normalColor);
            if (onHover) onHover(isHovered);
        }
    }
    else if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mousePos(event.mouseButton.x, event.mouseButton.y);
            if (isMouseOver(mousePos) && onClick) {
                onClick();
            }
        }
    }

    // Propagate event to children
    for (auto& child : children) {
        child->handleEvent(event);
    }
}

void Button::update(float deltaTime) {
    for (auto& child : children) {
        child->update(deltaTime);
    }
}

void Button::draw(sf::RenderTarget& target) const {
    if (!isVisible) return;

    target.draw(background, transform);
    target.draw(text, transform);

    for (const auto& child : children) {
        child->draw(target);
    }
}

// Panel Implementation
Panel::Panel()
    : UIElement()
{
    background.setFillColor(sf::Color::White);
}

void Panel::setBackgroundColor(const sf::Color& color) {
    background.setFillColor(color);
}

void Panel::setOutlineColor(const sf::Color& color) {
    background.setOutlineColor(color);
}

void Panel::setOutlineThickness(float thickness) {
    background.setOutlineThickness(thickness);
}

void Panel::handleEvent(const sf::Event& event) {
    if (!isEnabled || !isVisible) return;

    for (auto& child : children) {
        child->handleEvent(event);
    }
}

void Panel::update(float deltaTime) {
    for (auto& child : children) {
        child->update(deltaTime);
    }
}

void Panel::draw(sf::RenderTarget& target) const {
    if (!isVisible) return;

    target.draw(background, transform);

    for (const auto& child : children) {
        child->draw(target);
    }
}

// Label Implementation
Label::Label()
    : UIElement()
{}

Label::Label(const std::string& labelText)
    : Label()
{
    setText(labelText);
}

void Label::setText(const std::string& labelText) {
    text.setString(labelText);
    // Update size based on text bounds
    sf::FloatRect textBounds = text.getLocalBounds();
    size = sf::Vector2f(textBounds.width, textBounds.height);
}

void Label::setTextColor(const sf::Color& color) {
    text.setFillColor(color);
}

void Label::setFont(const sf::Font& font) {
    text.setFont(font);
    setText(text.getString()); // Update size
}

void Label::setCharacterSize(unsigned int size) {
    text.setCharacterSize(size);
    setText(text.getString()); // Update size
}

void Label::setAlignment(sf::Text::Style alignment) {
    text.setStyle(alignment);
}

void Label::handleEvent(const sf::Event& event) {
    if (!isEnabled || !isVisible) return;

    for (auto& child : children) {
        child->handleEvent(event);
    }
}

void Label::update(float deltaTime) {
    for (auto& child : children) {
        child->update(deltaTime);
    }
}

void Label::draw(sf::RenderTarget& target) const {
    if (!isVisible) return;

    target.draw(text, transform);

    for (const auto& child : children) {
        child->draw(target);
    }
}

// UISystem Implementation
void UISystem::handleEvent(const sf::Event& event) {
    for (auto& [name, element] : elements) {
        element->handleEvent(event);
    }
}

void UISystem::update(float deltaTime) {
    for (auto& [name, element] : elements) {
        element->update(deltaTime);
    }
}

void UISystem::draw(sf::RenderWindow& window) {
    for (auto& [name, element] : elements) {
        element->draw(window);
    }
}

UIElement* UISystem::getElement(const std::string& name) {
    auto it = elements.find(name);
    return it != elements.end() ? it->second.get() : nullptr;
}

void UISystem::removeElement(const std::string& name) {
    elements.erase(name);
}

void UISystem::clearElements() {
    elements.clear();
}

void UISystem::loadFont(const std::string& name, const std::string& filename) {
    auto font = std::make_unique<sf::Font>();
    if (font->loadFromFile(filename)) {
        fonts[name] = std::move(font);
    }
}

sf::Font* UISystem::getFont(const std::string& name) {
    auto it = fonts.find(name);
    return it != fonts.end() ? it->second.get() : nullptr;
}