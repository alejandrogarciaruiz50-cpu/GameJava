#ifndef COLLISION_SYSTEM_HPP
#define COLLISION_SYSTEM_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <functional>
#include <string>
#include <map>

class CollisionSystem {
public:
    // Collision shapes
    class CollisionShape {
    public:
        virtual ~CollisionShape() = default;
        virtual bool intersects(const CollisionShape* other) const = 0;
        virtual void debugDraw(sf::RenderWindow& window) const = 0;
        virtual sf::Vector2f getCenter() const = 0;
    };

    class CircleShape : public CollisionShape {
    public:
        CircleShape(const sf::Vector2f& center, float radius);
        bool intersects(const CollisionShape* other) const override;
        void debugDraw(sf::RenderWindow& window) const override;
        sf::Vector2f getCenter() const override { return center; }
        float getRadius() const { return radius; }

    private:
        sf::Vector2f center;
        float radius;
    };

    class RectangleShape : public CollisionShape {
    public:
        RectangleShape(const sf::Vector2f& position, const sf::Vector2f& size, float rotation = 0.0f);
        bool intersects(const CollisionShape* other) const override;
        void debugDraw(sf::RenderWindow& window) const override;
        sf::Vector2f getCenter() const override;
        const sf::Vector2f& getSize() const { return size; }
        float getRotation() const { return rotation; }

    private:
        sf::Vector2f position;
        sf::Vector2f size;
        float rotation;
    };

    // Collision object that can be registered with the system
    class CollisionObject {
    public:
        CollisionObject(std::unique_ptr<CollisionShape> shape, const std::string& tag = "");
        virtual ~CollisionObject() = default;

        void setPosition(const sf::Vector2f& pos);
        void setRotation(float angle);
        void setTag(const std::string& tag) { this->tag = tag; }
        const std::string& getTag() const { return tag; }
        
        CollisionShape* getShape() const { return shape.get(); }
        bool isEnabled() const { return enabled; }
        void setEnabled(bool value) { enabled = value; }

        void onCollision(CollisionObject* other);
        void setCollisionCallback(std::function<void(CollisionObject*)> callback) {
            onCollisionCallback = callback;
        }

    private:
        std::unique_ptr<CollisionShape> shape;
        std::string tag;
        bool enabled;
        std::function<void(CollisionObject*)> onCollisionCallback;
    };

    static CollisionSystem& getInstance() {
        static CollisionSystem instance;
        return instance;
    }

    // Object Management
    void addObject(std::unique_ptr<CollisionObject> object);
    void removeObject(CollisionObject* object);
    void clear();

    // Collision Detection
    void update();
    std::vector<CollisionObject*> getCollisions(CollisionObject* object) const;
    std::vector<CollisionObject*> getObjectsInRadius(const sf::Vector2f& point, float radius) const;
    std::vector<CollisionObject*> getObjectsByTag(const std::string& tag) const;

    // Spatial Partitioning
    void setGridSize(float size);
    void enableDebugDraw(bool enable) { debugDraw = enable; }
    void debugRender(sf::RenderWindow& window);

private:
    CollisionSystem();
    CollisionSystem(const CollisionSystem&) = delete;
    CollisionSystem& operator=(const CollisionSystem&) = delete;

    // Spatial partitioning grid cell
    struct GridCell {
        std::vector<CollisionObject*> objects;
    };

    std::vector<std::unique_ptr<CollisionObject>> objects;
    std::map<std::pair<int, int>, GridCell> grid;
    float gridCellSize;
    bool debugDraw;

    void updateGrid();
    std::vector<GridCell*> getRelevantCells(const CollisionShape* shape);
    bool checkCollision(CollisionObject* a, CollisionObject* b) const;
    std::pair<int, int> worldToGrid(const sf::Vector2f& position) const;
};

#endif // COLLISION_SYSTEM_HPP