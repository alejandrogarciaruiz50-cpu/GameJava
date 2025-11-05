#pragma once

#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>
#include <functional>
#include <unordered_map>
#include <string>
#include <vector>
#include <memory>

class InputSystem {
public:
    using ActionCallback = std::function<void()>;
    using AxisCallback = std::function<void(float)>;

    static InputSystem& getInstance() {
        static InputSystem instance;
        return instance;
    }

    // Action bindings
    void bindAction(const std::string& actionName, sf::Keyboard::Key key, bool onPress = true);
    void bindAction(const std::string& actionName, sf::Mouse::Button button, bool onPress = true);
    void bindActionCallback(const std::string& actionName, ActionCallback callback);

    // Axis bindings
    void bindAxis(const std::string& axisName, sf::Keyboard::Key positiveKey, sf::Keyboard::Key negativeKey);
    void bindAxisCallback(const std::string& axisName, AxisCallback callback);

    // Input processing
    void update();
    void processEvent(const sf::Event& event);

    // State queries
    bool isActionPressed(const std::string& actionName) const;
    float getAxisValue(const std::string& axisName) const;

    // Configuration
    void setAxisSensitivity(float sensitivity) { axisSensitivity = sensitivity; }
    void clearBindings();

private:
    InputSystem() : axisSensitivity(1.0f) {}
    InputSystem(const InputSystem&) = delete;
    InputSystem& operator=(const InputSystem&) = delete;

    struct ActionBinding {
        enum class Type { Keyboard, Mouse };
        Type type;
        union {
            sf::Keyboard::Key key;
            sf::Mouse::Button button;
        };
        bool onPress;
        bool isPressed;
        std::vector<ActionCallback> callbacks;
    };

    struct AxisBinding {
        sf::Keyboard::Key positiveKey;
        sf::Keyboard::Key negativeKey;
        float currentValue;
        std::vector<AxisCallback> callbacks;
    };

    std::unordered_map<std::string, ActionBinding> actionBindings;
    std::unordered_map<std::string, AxisBinding> axisBindings;
    float axisSensitivity;
};