#pragma once

#include <SFML/System/Vector2.hpp>
#include <memory>
#include <vector>
#include <functional>

class PhysicsSystem {
public:
    struct PhysicsProperties {
        float mass = 1.0f;
        float friction = 0.5f;
        float restitution = 0.5f;
        float linearDamping = 0.01f;
        float angularDamping = 0.01f;
        bool isStatic = false;
        bool isTrigger = false;
    };

    class PhysicsBody {
    public:
        explicit PhysicsBody(const PhysicsProperties& props = PhysicsProperties());
        
        // Kinematics
        void setPosition(const sf::Vector2f& pos);
        void setRotation(float angle);
        void setVelocity(const sf::Vector2f& vel);
        void setAngularVelocity(float omega);
        
        const sf::Vector2f& getPosition() const { return position; }
        float getRotation() const { return rotation; }
        const sf::Vector2f& getVelocity() const { return velocity; }
        float getAngularVelocity() const { return angularVelocity; }
        
        // Forces
        void applyForce(const sf::Vector2f& force);
        void applyImpulse(const sf::Vector2f& impulse);
        void applyTorque(float torque);
        void applyAngularImpulse(float impulse);
        
        // Properties
        void setMass(float mass);
        void setFriction(float friction);
        void setRestitution(float restitution);
        void setLinearDamping(float damping);
        void setAngularDamping(float damping);
        void setStatic(bool isStatic);
        void setTrigger(bool isTrigger);
        
        float getMass() const { return properties.mass; }
        float getFriction() const { return properties.friction; }
        float getRestitution() const { return properties.restitution; }
        bool isStatic() const { return properties.isStatic; }
        bool isTrigger() const { return properties.isTrigger; }
        
        // Callbacks
        using CollisionCallback = std::function<void(PhysicsBody*, const sf::Vector2f&)>;
        void setOnCollisionEnter(CollisionCallback callback);
        void setOnCollisionExit(CollisionCallback callback);
        void setOnTriggerEnter(CollisionCallback callback);
        void setOnTriggerExit(CollisionCallback callback);
        
    private:
        friend class PhysicsSystem;
        
        void integrate(float deltaTime);
        void handleCollision(PhysicsBody* other, const sf::Vector2f& normal);
        void handleTrigger(PhysicsBody* other, const sf::Vector2f& normal);
        
        PhysicsProperties properties;
        sf::Vector2f position;
        float rotation;
        sf::Vector2f velocity;
        float angularVelocity;
        sf::Vector2f force;
        float torque;
        
        CollisionCallback onCollisionEnter;
        CollisionCallback onCollisionExit;
        CollisionCallback onTriggerEnter;
        CollisionCallback onTriggerExit;
        
        std::vector<PhysicsBody*> currentCollisions;
    };

    static PhysicsSystem& getInstance() {
        static PhysicsSystem instance;
        return instance;
    }

    // Body management
    PhysicsBody* createBody(const PhysicsProperties& props = PhysicsProperties());
    void destroyBody(PhysicsBody* body);
    void clear();
    
    // System properties
    void setGravity(const sf::Vector2f& gravity);
    const sf::Vector2f& getGravity() const { return gravity; }
    
    void setTimeStep(float step);
    float getTimeStep() const { return timeStep; }
    
    void setVelocityIterations(int iterations);
    void setPositionIterations(int iterations);
    
    // System control
    void update(float deltaTime);
    void pause();
    void resume();
    
    // Queries
    std::vector<PhysicsBody*> getBodysInRadius(const sf::Vector2f& point, float radius) const;
    std::vector<PhysicsBody*> getBodysInBox(const sf::Vector2f& min, const sf::Vector2f& max) const;
    PhysicsBody* raycast(const sf::Vector2f& start, const sf::Vector2f& direction, float maxDistance) const;

private:
    PhysicsSystem();
    PhysicsSystem(const PhysicsSystem&) = delete;
    PhysicsSystem& operator=(const PhysicsSystem&) = delete;
    
    void integrateBodys(float deltaTime);
    void resolveCollisions();
    void resolveCollision(PhysicsBody* a, PhysicsBody* b, const sf::Vector2f& normal);
    
    std::vector<std::unique_ptr<PhysicsBody>> bodys;
    sf::Vector2f gravity;
    float timeStep;
    int velocityIterations;
    int positionIterations;
    bool paused;
};