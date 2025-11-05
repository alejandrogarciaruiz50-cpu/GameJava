#include "EventSystem.hpp"

void EventSystem::addEventListener(const std::string& eventType, 
                                 std::function<void(const Event&)> callback) {
    auto listener = std::make_shared<EventListener>(eventType, callback);
    EventListenerEntry entry{nextListenerId++, listener};
    eventListeners[eventType].push_back(entry);
}

void EventSystem::removeEventListener(const std::string& eventType, size_t listenerId) {
    auto it = eventListeners.find(eventType);
    if (it != eventListeners.end()) {
        auto& listeners = it->second;
        listeners.erase(
            std::remove_if(listeners.begin(), listeners.end(),
                [listenerId](const EventListenerEntry& entry) {
                    return entry.id == listenerId;
                }),
            listeners.end()
        );

        // Remove empty event type entry
        if (listeners.empty()) {
            eventListeners.erase(it);
        }
    }
}

void EventSystem::clearEventListeners(const std::string& eventType) {
    eventListeners.erase(eventType);
}

void EventSystem::clearAllEventListeners() {
    eventListeners.clear();
    eventQueue.clear();
}

void EventSystem::dispatchEvent(const Event& event) {
    if (queueEvents) {
        eventQueue.push_back(std::make_unique<Event>(event));
        return;
    }

    auto it = eventListeners.find(event.getType());
    if (it != eventListeners.end()) {
        // Create a copy of the listeners vector to allow for safe modification
        // during event handling
        auto listenersCopy = it->second;
        for (const auto& entry : listenersCopy) {
            entry.listener->handleEvent(event);
        }
    }
}

void EventSystem::dispatchEvent(const std::string& eventType) {
    Event event(eventType);
    dispatchEvent(event);
}

void EventSystem::update() {
    if (!queueEvents || eventQueue.empty()) {
        return;
    }

    // Process all queued events
    std::vector<std::unique_ptr<Event>> currentQueue;
    currentQueue.swap(eventQueue);

    for (const auto& event : currentQueue) {
        auto it = eventListeners.find(event->getType());
        if (it != eventListeners.end()) {
            auto listenersCopy = it->second;
            for (const auto& entry : listenersCopy) {
                entry.listener->handleEvent(*event);
            }
        }
    }
}