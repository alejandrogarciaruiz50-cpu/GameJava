#include "PhysicsSystem.hpp"
#include <algorithm>
#include <cmath>

// PhysicsBody Implementation
PhysicsSystem::PhysicsBody::PhysicsBody(const PhysicsProperties& props)
    : properties(props)
    , position(0, 0)
    , rotation(0)
    , velocity(0, 0)
    , angularVelocity(0)
    , force(0, 0)
    , torque(0)
{}

void PhysicsSystem::PhysicsBody::setPosition(const sf::Vector2f& pos) {
    position = pos;
}

void PhysicsSystem::PhysicsBody::setRotation(float angle) {
    rotation = angle;
}

void PhysicsSystem::PhysicsBody::setVelocity(const sf::Vector2f& vel) {
    velocity = vel;
}

void PhysicsSystem::PhysicsBody::setAngularVelocity(float omega) {
    angularVelocity = omega;
}

void PhysicsSystem::PhysicsBody::applyForce(const sf::Vector2f& f) {
    if (!properties.isStatic) {
        force += f;
    }
}

void PhysicsSystem::PhysicsBody::applyImpulse(const sf::Vector2f& impulse) {
    if (!properties.isStatic) {
        velocity += impulse * (1.0f / properties.mass);
    }
}

void PhysicsSystem::PhysicsBody::applyTorque(float t) {
    if (!properties.isStatic) {
        torque += t;
    }
}

void PhysicsSystem::PhysicsBody::applyAngularImpulse(float impulse) {
    if (!properties.isStatic) {
        angularVelocity += impulse * (1.0f / properties.mass);
    }
}

void PhysicsSystem::PhysicsBody::setMass(float mass) {
    properties.mass = mass;
}

void PhysicsSystem::PhysicsBody::setFriction(float friction) {
    properties.friction = friction;
}

void PhysicsSystem::PhysicsBody::setRestitution(float restitution) {
    properties.restitution = restitution;
}

void PhysicsSystem::PhysicsBody::setLinearDamping(float damping) {
    properties.linearDamping = damping;
}

void PhysicsSystem::PhysicsBody::setAngularDamping(float damping) {
    properties.angularDamping = damping;
}

void PhysicsSystem::PhysicsBody::setStatic(bool isStatic) {
    properties.isStatic = isStatic;
    if (isStatic) {
        velocity = sf::Vector2f(0, 0);
        angularVelocity = 0;
    }
}

void PhysicsSystem::PhysicsBody::setTrigger(bool isTrigger) {
    properties.isTrigger = isTrigger;
}

void PhysicsSystem::PhysicsBody::setOnCollisionEnter(CollisionCallback callback) {
    onCollisionEnter = callback;
}

void PhysicsSystem::PhysicsBody::setOnCollisionExit(CollisionCallback callback) {
    onCollisionExit = callback;
}

void PhysicsSystem::PhysicsBody::setOnTriggerEnter(CollisionCallback callback) {
    onTriggerEnter = callback;
}

void PhysicsSystem::PhysicsBody::setOnTriggerExit(CollisionCallback callback) {
    onTriggerExit = callback;
}

void PhysicsSystem::PhysicsBody::integrate(float deltaTime) {
    if (properties.isStatic) return;

    // Update velocity
    velocity += (force * (1.0f / properties.mass) + PhysicsSystem::getInstance().getGravity()) * deltaTime;
    angularVelocity += torque * (1.0f / properties.mass) * deltaTime;

    // Apply damping
    velocity *= std::pow(1.0f - properties.linearDamping, deltaTime);
    angularVelocity *= std::pow(1.0f - properties.angularDamping, deltaTime);

    // Update position
    position += velocity * deltaTime;
    rotation += angularVelocity * deltaTime;

    // Clear forces
    force = sf::Vector2f(0, 0);
    torque = 0;
}

void PhysicsSystem::PhysicsBody::handleCollision(PhysicsBody* other, const sf::Vector2f& normal) {
    // Check if this is a new collision
    auto it = std::find(currentCollisions.begin(), currentCollisions.end(), other);
    if (it == currentCollisions.end()) {
        currentCollisions.push_back(other);
        if (onCollisionEnter) {
            onCollisionEnter(other, normal);
        }
    }
}

void PhysicsSystem::PhysicsBody::handleTrigger(PhysicsBody* other, const sf::Vector2f& normal) {
    // Check if this is a new trigger
    auto it = std::find(currentCollisions.begin(), currentCollisions.end(), other);
    if (it == currentCollisions.end()) {
        currentCollisions.push_back(other);
        if (onTriggerEnter) {
            onTriggerEnter(other, normal);
        }
    }
}

// PhysicsSystem Implementation
PhysicsSystem::PhysicsSystem()
    : gravity(0, 0)
    , timeStep(1.0f / 60.0f)
    , velocityIterations(8)
    , positionIterations(3)
    , paused(false)
{}

PhysicsSystem::PhysicsBody* PhysicsSystem::createBody(const PhysicsProperties& props) {
    bodys.push_back(std::make_unique<PhysicsBody>(props));
    return bodys.back().get();
}

void PhysicsSystem::destroyBody(PhysicsBody* body) {
    bodys.erase(
        std::remove_if(bodys.begin(), bodys.end(),
            [body](const auto& ptr) { return ptr.get() == body; }),
        bodys.end()
    );
}

void PhysicsSystem::clear() {
    bodys.clear();
}

void PhysicsSystem::setGravity(const sf::Vector2f& g) {
    gravity = g;
}

void PhysicsSystem::setTimeStep(float step) {
    timeStep = step;
}

void PhysicsSystem::setVelocityIterations(int iterations) {
    velocityIterations = iterations;
}

void PhysicsSystem::setPositionIterations(int iterations) {
    positionIterations = iterations;
}

void PhysicsSystem::update(float deltaTime) {
    if (paused) return;

    float stepTime = timeStep;
    while (deltaTime > 0.0f) {
        float dt = std::min(deltaTime, stepTime);
        
        integrateBodys(dt);
        resolveCollisions();
        
        deltaTime -= dt;
    }
}

void PhysicsSystem::pause() {
    paused = true;
}

void PhysicsSystem::resume() {
    paused = false;
}

std::vector<PhysicsSystem::PhysicsBody*> PhysicsSystem::getBodysInRadius(
    const sf::Vector2f& point, float radius) const {
    std::vector<PhysicsBody*> result;
    float radiusSq = radius * radius;

    for (const auto& body : bodys) {
        sf::Vector2f diff = body->getPosition() - point;
        if (diff.x * diff.x + diff.y * diff.y <= radiusSq) {
            result.push_back(body.get());
        }
    }

    return result;
}

std::vector<PhysicsSystem::PhysicsBody*> PhysicsSystem::getBodysInBox(
    const sf::Vector2f& min, const sf::Vector2f& max) const {
    std::vector<PhysicsBody*> result;

    for (const auto& body : bodys) {
        const sf::Vector2f& pos = body->getPosition();
        if (pos.x >= min.x && pos.x <= max.x && pos.y >= min.y && pos.y <= max.y) {
            result.push_back(body.get());
        }
    }

    return result;
}

PhysicsSystem::PhysicsBody* PhysicsSystem::raycast(
    const sf::Vector2f& start, const sf::Vector2f& direction, float maxDistance) const {
    // Implement raycast using collision shapes from CollisionSystem
    // This is a simplified implementation
    return nullptr;
}

void PhysicsSystem::integrateBodys(float deltaTime) {
    for (auto& body : bodys) {
        body->integrate(deltaTime);
    }
}

void PhysicsSystem::resolveCollisions() {
    // Use collision detection from CollisionSystem
    // This is where we would integrate with the existing CollisionSystem
    
    // For each collision detected:
    // 1. Calculate collision response
    // 2. Apply impulses
    // 3. Update collision/trigger callbacks
}