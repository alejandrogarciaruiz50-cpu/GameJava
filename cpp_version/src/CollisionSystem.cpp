#include "CollisionSystem.hpp"
#include <cmath>
#include <algorithm>

// CircleShape Implementation
CollisionSystem::CircleShape::CircleShape(const sf::Vector2f& center, float radius)
    : center(center), radius(radius) {}

bool CollisionSystem::CircleShape::intersects(const CollisionShape* other) const {
    if (auto circle = dynamic_cast<const CircleShape*>(other)) {
        // Circle-Circle collision
        sf::Vector2f diff = center - circle->center;
        float distSq = diff.x * diff.x + diff.y * diff.y;
        float radSum = radius + circle->radius;
        return distSq <= radSum * radSum;
    }
    
    if (auto rect = dynamic_cast<const RectangleShape*>(other)) {
        // Circle-Rectangle collision
        sf::Vector2f rectCenter = rect->getCenter();
        sf::Vector2f rectHalfSize = rect->getSize() * 0.5f;
        float rectRotation = rect->getRotation();
        
        // Transform circle position to rectangle's local space
        sf::Vector2f localCirclePos = center - rectCenter;
        float cos = std::cos(-rectRotation * M_PI / 180.0f);
        float sin = std::sin(-rectRotation * M_PI / 180.0f);
        sf::Vector2f rotatedCirclePos(
            localCirclePos.x * cos - localCirclePos.y * sin,
            localCirclePos.x * sin + localCirclePos.y * cos
        );
        
        // Find closest point on rectangle to circle center
        sf::Vector2f closest = rotatedCirclePos;
        closest.x = std::clamp(closest.x, -rectHalfSize.x, rectHalfSize.x);
        closest.y = std::clamp(closest.y, -rectHalfSize.y, rectHalfSize.y);
        
        // Calculate distance between closest point and circle center
        sf::Vector2f diff = rotatedCirclePos - closest;
        float distSq = diff.x * diff.x + diff.y * diff.y;
        return distSq <= radius * radius;
    }
    
    return false;
}

void CollisionSystem::CircleShape::debugDraw(sf::RenderWindow& window) const {
    sf::CircleShape shape(radius);
    shape.setPosition(center - sf::Vector2f(radius, radius));
    shape.setFillColor(sf::Color::Transparent);
    shape.setOutlineColor(sf::Color::Green);
    shape.setOutlineThickness(1.0f);
    window.draw(shape);
}

// RectangleShape Implementation
CollisionSystem::RectangleShape::RectangleShape(const sf::Vector2f& position, 
                                               const sf::Vector2f& size,
                                               float rotation)
    : position(position), size(size), rotation(rotation) {}

bool CollisionSystem::RectangleShape::intersects(const CollisionShape* other) const {
    if (auto circle = dynamic_cast<const CircleShape*>(other)) {
        return circle->intersects(this);
    }
    
    if (auto rect = dynamic_cast<const RectangleShape*>(other)) {
        // Rectangle-Rectangle collision using Separating Axis Theorem (SAT)
        // Simplified implementation for axis-aligned rectangles
        if (rotation == 0 && rect->rotation == 0) {
            sf::Vector2f centerDiff = getCenter() - rect->getCenter();
            sf::Vector2f totalHalfSize = (size + rect->size) * 0.5f;
            return std::abs(centerDiff.x) <= totalHalfSize.x &&
                   std::abs(centerDiff.y) <= totalHalfSize.y;
        }
        
        // TODO: Implement rotated rectangle collision using SAT
        return false;
    }
    
    return false;
}

void CollisionSystem::RectangleShape::debugDraw(sf::RenderWindow& window) const {
    sf::RectangleShape shape(size);
    shape.setPosition(position);
    shape.setRotation(rotation);
    shape.setFillColor(sf::Color::Transparent);
    shape.setOutlineColor(sf::Color::Green);
    shape.setOutlineThickness(1.0f);
    window.draw(shape);
}

sf::Vector2f CollisionSystem::RectangleShape::getCenter() const {
    return position + size * 0.5f;
}

// CollisionObject Implementation
CollisionSystem::CollisionObject::CollisionObject(std::unique_ptr<CollisionShape> shape,
                                                const std::string& tag)
    : shape(std::move(shape))
    , tag(tag)
    , enabled(true) {}

void CollisionSystem::CollisionObject::setPosition(const sf::Vector2f& pos) {
    // Update shape position based on type
    if (auto circle = dynamic_cast<CircleShape*>(shape.get())) {
        circle = new CircleShape(pos, circle->getRadius());
    } else if (auto rect = dynamic_cast<RectangleShape*>(shape.get())) {
        rect = new RectangleShape(pos, rect->getSize(), rect->getRotation());
    }
}

void CollisionSystem::CollisionObject::setRotation(float angle) {
    if (auto rect = dynamic_cast<RectangleShape*>(shape.get())) {
        rect = new RectangleShape(rect->getCenter() - rect->getSize() * 0.5f,
                                rect->getSize(), angle);
    }
}

void CollisionSystem::CollisionObject::onCollision(CollisionObject* other) {
    if (onCollisionCallback) {
        onCollisionCallback(other);
    }
}

// CollisionSystem Implementation
CollisionSystem::CollisionSystem()
    : gridCellSize(100.0f)
    , debugDraw(false) {}

void CollisionSystem::addObject(std::unique_ptr<CollisionObject> object) {
    objects.push_back(std::move(object));
}

void CollisionSystem::removeObject(CollisionObject* object) {
    objects.erase(
        std::remove_if(objects.begin(), objects.end(),
            [object](const auto& ptr) { return ptr.get() == object; }),
        objects.end()
    );
}

void CollisionSystem::clear() {
    objects.clear();
    grid.clear();
}

void CollisionSystem::update() {
    updateGrid();
    
    // Check collisions
    for (const auto& obj : objects) {
        if (!obj->isEnabled()) continue;
        
        auto cells = getRelevantCells(obj->getShape());
        for (const auto& cell : cells) {
            for (auto* other : cell->objects) {
                if (other == obj.get() || !other->isEnabled()) continue;
                
                if (checkCollision(obj.get(), other)) {
                    obj->onCollision(other);
                    other->onCollision(obj.get());
                }
            }
        }
    }
}

std::vector<CollisionSystem::CollisionObject*> CollisionSystem::getCollisions(
    CollisionObject* object) const {
    std::vector<CollisionObject*> result;
    if (!object->isEnabled()) return result;
    
    auto cells = getRelevantCells(object->getShape());
    for (const auto& cell : cells) {
        for (auto* other : cell->objects) {
            if (other == object || !other->isEnabled()) continue;
            
            if (checkCollision(object, other)) {
                result.push_back(other);
            }
        }
    }
    
    return result;
}

std::vector<CollisionSystem::CollisionObject*> CollisionSystem::getObjectsInRadius(
    const sf::Vector2f& point, float radius) const {
    std::vector<CollisionObject*> result;
    CircleShape queryShape(point, radius);
    
    auto cells = getRelevantCells(&queryShape);
    for (const auto& cell : cells) {
        for (auto* obj : cell->objects) {
            if (!obj->isEnabled()) continue;
            
            if (obj->getShape()->intersects(&queryShape)) {
                result.push_back(obj);
            }
        }
    }
    
    return result;
}

std::vector<CollisionSystem::CollisionObject*> CollisionSystem::getObjectsByTag(
    const std::string& tag) const {
    std::vector<CollisionObject*> result;
    
    for (const auto& obj : objects) {
        if (obj->isEnabled() && obj->getTag() == tag) {
            result.push_back(obj.get());
        }
    }
    
    return result;
}

void CollisionSystem::setGridSize(float size) {
    gridCellSize = size;
    updateGrid();
}

void CollisionSystem::debugRender(sf::RenderWindow& window) {
    if (!debugDraw) return;
    
    // Draw grid
    sf::RectangleShape cellShape(sf::Vector2f(gridCellSize, gridCellSize));
    cellShape.setFillColor(sf::Color::Transparent);
    cellShape.setOutlineColor(sf::Color(128, 128, 128, 128));
    cellShape.setOutlineThickness(1.0f);
    
    for (const auto& [coords, cell] : grid) {
        cellShape.setPosition(coords.first * gridCellSize, coords.second * gridCellSize);
        window.draw(cellShape);
    }
    
    // Draw collision shapes
    for (const auto& obj : objects) {
        if (obj->isEnabled()) {
            obj->getShape()->debugDraw(window);
        }
    }
}

void CollisionSystem::updateGrid() {
    grid.clear();
    
    for (const auto& obj : objects) {
        if (!obj->isEnabled()) continue;
        
        auto cells = getRelevantCells(obj->getShape());
        for (auto* cell : cells) {
            cell->objects.push_back(obj.get());
        }
    }
}

std::vector<CollisionSystem::GridCell*> CollisionSystem::getRelevantCells(
    const CollisionShape* shape) {
    std::vector<GridCell*> result;
    
    // Calculate grid coordinates range
    sf::Vector2f center = shape->getCenter();
    float radius = 0.0f;
    
    if (auto circle = dynamic_cast<const CircleShape*>(shape)) {
        radius = circle->getRadius();
    } else if (auto rect = dynamic_cast<const RectangleShape*>(shape)) {
        auto size = rect->getSize();
        radius = std::sqrt(size.x * size.x + size.y * size.y) * 0.5f;
    }
    
    auto [minX, minY] = worldToGrid(center - sf::Vector2f(radius, radius));
    auto [maxX, maxY] = worldToGrid(center + sf::Vector2f(radius, radius));
    
    for (int y = minY; y <= maxY; ++y) {
        for (int x = minX; x <= maxX; ++x) {
            result.push_back(&grid[{x, y}]);
        }
    }
    
    return result;
}

bool CollisionSystem::checkCollision(CollisionObject* a, CollisionObject* b) const {
    return a->getShape()->intersects(b->getShape());
}

std::pair<int, int> CollisionSystem::worldToGrid(const sf::Vector2f& position) const {
    return {
        static_cast<int>(std::floor(position.x / gridCellSize)),
        static_cast<int>(std::floor(position.y / gridCellSize))
    };
}