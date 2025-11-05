#ifndef INPUT_MANAGER_HPP
#define INPUT_MANAGER_HPP

#include <SFML/Window.hpp>
#include <functional>
#include <map>
#include <string>
#include <vector>
#include <memory>

class InputManager {
public:
    // Action types that can be bound to inputs
    enum class ActionType {
        PRESSED,
        RELEASED,
        HELD,
        AXIS
    };

    // Input states for digital inputs
    enum class InputState {
        NONE,
        JUST_PRESSED,
        PRESSED,
        JUST_RELEASED
    };

    static InputManager& getInstance() {
        static InputManager instance;
        return instance;
    }

    // Action Management
    void bindAction(const std::string& actionName, sf::Keyboard::Key key, ActionType type);
    void bindAction(const std::string& actionName, sf::Mouse::Button button, ActionType type);
    void bindAxis(const std::string& axisName, sf::Keyboard::Key positive, sf::Keyboard::Key negative);
    void bindMouseAxis(const std::string& axisName, bool isXAxis);

    // Action Callbacks
    void addActionCallback(const std::string& actionName, 
                         std::function<void(const std::string&)> callback);
    void addAxisCallback(const std::string& axisName, 
                        std::function<void(const std::string&, float)> callback);

    // State Updates
    void update();
    void handleEvent(const sf::Event& event);
    void reset();

    // State Queries
    bool isActionPressed(const std::string& actionName) const;
    bool isActionJustPressed(const std::string& actionName) const;
    bool isActionJustReleased(const std::string& actionName) const;
    float getAxisValue(const std::string& axisName) const;
    sf::Vector2f getMousePosition() const;
    sf::Vector2f getMouseDelta() const;

    // Configuration
    void setDeadZone(float value);
    void setMouseSensitivity(float value);
    void enableMouseLock(bool enable);

private:
    InputManager();
    InputManager(const InputManager&) = delete;
    InputManager& operator=(const InputManager&) = delete;

    struct ActionBinding {
        ActionType type;
        std::vector<sf::Keyboard::Key> keys;
        std::vector<sf::Mouse::Button> mouseButtons;
        InputState state;
        std::vector<std::function<void(const std::string&)>> callbacks;
    };

    struct AxisBinding {
        sf::Keyboard::Key positiveKey;
        sf::Keyboard::Key negativeKey;
        bool isMouseAxis;
        bool isXAxis;
        float value;
        std::vector<std::function<void(const std::string&, float)>> callbacks;
    };

    std::map<std::string, ActionBinding> actions;
    std::map<std::string, AxisBinding> axes;
    
    sf::Vector2f currentMousePos;
    sf::Vector2f lastMousePos;
    sf::Vector2f mouseDelta;
    float deadZone;
    float mouseSensitivity;
    bool mouseLocked;

    void updateKeyboardStates();
    void updateMouseStates();
    void updateAxisValues();
    void processActionCallbacks();
    void processAxisCallbacks();
    float calculateAxisValue(const AxisBinding& axis) const;
};

#endif // INPUT_MANAGER_HPP