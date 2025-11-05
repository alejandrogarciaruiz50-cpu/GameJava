#include "InputSystem.hpp"

void InputSystem::bindAction(const std::string& actionName, sf::Keyboard::Key key, bool onPress) {
    ActionBinding binding;
    binding.type = ActionBinding::Type::Keyboard;
    binding.key = key;
    binding.onPress = onPress;
    binding.isPressed = false;
    actionBindings[actionName] = binding;
}

void InputSystem::bindAction(const std::string& actionName, sf::Mouse::Button button, bool onPress) {
    ActionBinding binding;
    binding.type = ActionBinding::Type::Mouse;
    binding.button = button;
    binding.onPress = onPress;
    binding.isPressed = false;
    actionBindings[actionName] = binding;
}

void InputSystem::bindActionCallback(const std::string& actionName, ActionCallback callback) {
    if (auto it = actionBindings.find(actionName); it != actionBindings.end()) {
        it->second.callbacks.push_back(callback);
    }
}

void InputSystem::bindAxis(const std::string& axisName, sf::Keyboard::Key positiveKey, sf::Keyboard::Key negativeKey) {
    AxisBinding binding;
    binding.positiveKey = positiveKey;
    binding.negativeKey = negativeKey;
    binding.currentValue = 0.0f;
    axisBindings[axisName] = binding;
}

void InputSystem::bindAxisCallback(const std::string& axisName, AxisCallback callback) {
    if (auto it = axisBindings.find(axisName); it != axisBindings.end()) {
        it->second.callbacks.push_back(callback);
    }
}

void InputSystem::update() {
    // Update axis values
    for (auto& [name, binding] : axisBindings) {
        float targetValue = 0.0f;
        
        if (sf::Keyboard::isKeyPressed(binding.positiveKey)) {
            targetValue += 1.0f;
        }
        if (sf::Keyboard::isKeyPressed(binding.negativeKey)) {
            targetValue -= 1.0f;
        }

        // Smooth axis value changes
        float delta = targetValue - binding.currentValue;
        binding.currentValue += delta * axisSensitivity;

        // Notify callbacks
        if (binding.currentValue != 0.0f) {
            for (const auto& callback : binding.callbacks) {
                callback(binding.currentValue);
            }
        }
    }
}

void InputSystem::processEvent(const sf::Event& event) {
    for (auto& [name, binding] : actionBindings) {
        bool isTriggered = false;

        if (binding.type == ActionBinding::Type::Keyboard) {
            if (event.type == sf::Event::KeyPressed && event.key.code == binding.key) {
                isTriggered = binding.onPress;
                binding.isPressed = true;
            }
            else if (event.type == sf::Event::KeyReleased && event.key.code == binding.key) {
                isTriggered = !binding.onPress;
                binding.isPressed = false;
            }
        }
        else if (binding.type == ActionBinding::Type::Mouse) {
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == binding.button) {
                isTriggered = binding.onPress;
                binding.isPressed = true;
            }
            else if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == binding.button) {
                isTriggered = !binding.onPress;
                binding.isPressed = false;
            }
        }

        if (isTriggered) {
            for (const auto& callback : binding.callbacks) {
                callback();
            }
        }
    }
}

bool InputSystem::isActionPressed(const std::string& actionName) const {
    if (auto it = actionBindings.find(actionName); it != actionBindings.end()) {
        return it->second.isPressed;
    }
    return false;
}

float InputSystem::getAxisValue(const std::string& axisName) const {
    if (auto it = axisBindings.find(axisName); it != axisBindings.end()) {
        return it->second.currentValue;
    }
    return 0.0f;
}

void InputSystem::clearBindings() {
    actionBindings.clear();
    axisBindings.clear();
}