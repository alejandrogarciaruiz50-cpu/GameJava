#include "InputManager.hpp"
#include <algorithm>
#include <cmath>

InputManager::InputManager()
    : deadZone(0.1f)
    , mouseSensitivity(1.0f)
    , mouseLocked(false)
{
}

void InputManager::bindAction(const std::string& actionName, sf::Keyboard::Key key, ActionType type) {
    auto& binding = actions[actionName];
    binding.type = type;
    binding.keys.push_back(key);
    binding.state = InputState::NONE;
}

void InputManager::bindAction(const std::string& actionName, sf::Mouse::Button button, ActionType type) {
    auto& binding = actions[actionName];
    binding.type = type;
    binding.mouseButtons.push_back(button);
    binding.state = InputState::NONE;
}

void InputManager::bindAxis(const std::string& axisName, sf::Keyboard::Key positive, sf::Keyboard::Key negative) {
    auto& binding = axes[axisName];
    binding.positiveKey = positive;
    binding.negativeKey = negative;
    binding.isMouseAxis = false;
    binding.value = 0.0f;
}

void InputManager::bindMouseAxis(const std::string& axisName, bool isXAxis) {
    auto& binding = axes[axisName];
    binding.isMouseAxis = true;
    binding.isXAxis = isXAxis;
    binding.value = 0.0f;
}

void InputManager::addActionCallback(const std::string& actionName, 
                                   std::function<void(const std::string&)> callback) {
    if (auto it = actions.find(actionName); it != actions.end()) {
        it->second.callbacks.push_back(callback);
    }
}

void InputManager::addAxisCallback(const std::string& axisName, 
                                 std::function<void(const std::string&, float)> callback) {
    if (auto it = axes.find(axisName); it != axes.end()) {
        it->second.callbacks.push_back(callback);
    }
}

void InputManager::update() {
    lastMousePos = currentMousePos;
    if (mouseLocked) {
        sf::Vector2i center(400, 300); // Adjust based on window size
        sf::Mouse::setPosition(center);
        currentMousePos = sf::Vector2f(center);
    } else {
        currentMousePos = sf::Vector2f(sf::Mouse::getPosition());
    }
    mouseDelta = currentMousePos - lastMousePos;

    updateKeyboardStates();
    updateMouseStates();
    updateAxisValues();
    processActionCallbacks();
    processAxisCallbacks();
}

void InputManager::handleEvent(const sf::Event& event) {
    switch (event.type) {
        case sf::Event::KeyPressed:
            for (auto& [name, binding] : actions) {
                if (std::find(binding.keys.begin(), binding.keys.end(), event.key.code) != binding.keys.end()) {
                    if (binding.state == InputState::NONE || binding.state == InputState::JUST_RELEASED) {
                        binding.state = InputState::JUST_PRESSED;
                    }
                }
            }
            break;

        case sf::Event::KeyReleased:
            for (auto& [name, binding] : actions) {
                if (std::find(binding.keys.begin(), binding.keys.end(), event.key.code) != binding.keys.end()) {
                    binding.state = InputState::JUST_RELEASED;
                }
            }
            break;

        case sf::Event::MouseButtonPressed:
            for (auto& [name, binding] : actions) {
                if (std::find(binding.mouseButtons.begin(), binding.mouseButtons.end(), event.mouseButton.button) != binding.mouseButtons.end()) {
                    if (binding.state == InputState::NONE || binding.state == InputState::JUST_RELEASED) {
                        binding.state = InputState::JUST_PRESSED;
                    }
                }
            }
            break;

        case sf::Event::MouseButtonReleased:
            for (auto& [name, binding] : actions) {
                if (std::find(binding.mouseButtons.begin(), binding.mouseButtons.end(), event.mouseButton.button) != binding.mouseButtons.end()) {
                    binding.state = InputState::JUST_RELEASED;
                }
            }
            break;
    }
}

void InputManager::reset() {
    for (auto& [name, binding] : actions) {
        binding.state = InputState::NONE;
    }
    
    for (auto& [name, binding] : axes) {
        binding.value = 0.0f;
    }
    
    mouseDelta = sf::Vector2f(0, 0);
}

bool InputManager::isActionPressed(const std::string& actionName) const {
    if (auto it = actions.find(actionName); it != actions.end()) {
        return it->second.state == InputState::PRESSED || 
               it->second.state == InputState::JUST_PRESSED;
    }
    return false;
}

bool InputManager::isActionJustPressed(const std::string& actionName) const {
    if (auto it = actions.find(actionName); it != actions.end()) {
        return it->second.state == InputState::JUST_PRESSED;
    }
    return false;
}

bool InputManager::isActionJustReleased(const std::string& actionName) const {
    if (auto it = actions.find(actionName); it != actions.end()) {
        return it->second.state == InputState::JUST_RELEASED;
    }
    return false;
}

float InputManager::getAxisValue(const std::string& axisName) const {
    if (auto it = axes.find(axisName); it != axes.end()) {
        return it->second.value;
    }
    return 0.0f;
}

sf::Vector2f InputManager::getMousePosition() const {
    return currentMousePos;
}

sf::Vector2f InputManager::getMouseDelta() const {
    return mouseDelta * mouseSensitivity;
}

void InputManager::setDeadZone(float value) {
    deadZone = std::clamp(value, 0.0f, 1.0f);
}

void InputManager::setMouseSensitivity(float value) {
    mouseSensitivity = value;
}

void InputManager::enableMouseLock(bool enable) {
    mouseLocked = enable;
}

void InputManager::updateKeyboardStates() {
    for (auto& [name, binding] : actions) {
        switch (binding.state) {
            case InputState::JUST_PRESSED:
                binding.state = InputState::PRESSED;
                break;
            case InputState::JUST_RELEASED:
                binding.state = InputState::NONE;
                break;
            default:
                break;
        }
    }
}

void InputManager::updateMouseStates() {
    // Similar to updateKeyboardStates but for mouse buttons
}

void InputManager::updateAxisValues() {
    for (auto& [name, binding] : axes) {
        if (binding.isMouseAxis) {
            binding.value = binding.isXAxis ? mouseDelta.x * mouseSensitivity 
                                          : mouseDelta.y * mouseSensitivity;
        } else {
            binding.value = calculateAxisValue(binding);
        }
    }
}

void InputManager::processActionCallbacks() {
    for (const auto& [name, binding] : actions) {
        if (binding.state == InputState::JUST_PRESSED || 
            (binding.type == ActionType::HELD && binding.state == InputState::PRESSED)) {
            for (const auto& callback : binding.callbacks) {
                callback(name);
            }
        }
    }
}

void InputManager::processAxisCallbacks() {
    for (const auto& [name, binding] : axes) {
        if (std::abs(binding.value) > deadZone) {
            for (const auto& callback : binding.callbacks) {
                callback(name, binding.value);
            }
        }
    }
}

float InputManager::calculateAxisValue(const AxisBinding& axis) const {
    float value = 0.0f;
    if (sf::Keyboard::isKeyPressed(axis.positiveKey)) {
        value += 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(axis.negativeKey)) {
        value -= 1.0f;
    }
    return value;
}