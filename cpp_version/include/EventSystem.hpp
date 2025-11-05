#pragma once

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include <any>

class Event {
public:
    explicit Event(const std::string& type) : type(type) {}
    virtual ~Event() = default;

    const std::string& getType() const { return type; }
    
    template<typename T>
    void setData(const std::string& key, const T& value) {
        data[key] = value;
    }

    template<typename T>
    const T& getData(const std::string& key) const {
        return std::any_cast<const T&>(data.at(key));
    }

private:
    std::string type;
    std::unordered_map<std::string, std::any> data;
};

class EventListener {
public:
    using EventCallback = std::function<void(const Event&)>;
    
    EventListener(const std::string& eventType, EventCallback callback)
        : eventType(eventType), callback(callback) {}

    const std::string& getEventType() const { return eventType; }
    void handleEvent(const Event& event) { callback(event); }

private:
    std::string eventType;
    EventCallback callback;
};

class EventSystem {
public:
    static EventSystem& getInstance() {
        static EventSystem instance;
        return instance;
    }

    // Event registration
    void addEventListener(const std::string& eventType, std::function<void(const Event&)> callback);
    void removeEventListener(const std::string& eventType, size_t listenerId);
    void clearEventListeners(const std::string& eventType);
    void clearAllEventListeners();

    // Event dispatch
    void dispatchEvent(const Event& event);
    void dispatchEvent(const std::string& eventType);

    // Event queue management
    void update();
    void setQueueEvents(bool queue) { queueEvents = queue; }
    bool isQueueing() const { return queueEvents; }

private:
    EventSystem() : queueEvents(false) {}
    EventSystem(const EventSystem&) = delete;
    EventSystem& operator=(const EventSystem&) = delete;

    struct EventListenerEntry {
        size_t id;
        std::shared_ptr<EventListener> listener;
    };

    std::unordered_map<std::string, std::vector<EventListenerEntry>> eventListeners;
    std::vector<std::unique_ptr<Event>> eventQueue;
    bool queueEvents;
    size_t nextListenerId = 1;
};