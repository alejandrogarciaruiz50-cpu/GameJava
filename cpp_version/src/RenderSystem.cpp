#include "RenderSystem.hpp"
#include <algorithm>

void RenderSystem::initialize(unsigned int windowWidth, unsigned int windowHeight) {
    screenWidth = windowWidth;
    screenHeight = windowHeight;
    defaultView = sf::View(sf::FloatRect(0, 0, windowWidth, windowHeight));
    currentView = defaultView;

    intermediateTexture = std::make_unique<sf::RenderTexture>();
    intermediateTexture->create(windowWidth, windowHeight);
}

void RenderSystem::createLayer(const std::string& name, int order) {
    RenderLayer layer;
    layer.order = order;
    layer.visible = true;
    layer.usePostProcess = false;
    layer.renderTexture = std::make_unique<sf::RenderTexture>();
    layer.renderTexture->create(screenWidth, screenHeight);
    layers[name] = std::move(layer);
    sortLayers();
}

void RenderSystem::removeLayer(const std::string& name) {
    layers.erase(name);
}

void RenderSystem::setLayerOrder(const std::string& name, int order) {
    auto it = layers.find(name);
    if (it != layers.end()) {
        it->second.order = order;
        sortLayers();
    }
}

void RenderSystem::setLayerVisible(const std::string& name, bool visible) {
    auto it = layers.find(name);
    if (it != layers.end()) {
        it->second.visible = visible;
    }
}

void RenderSystem::clearLayer(const std::string& name) {
    auto it = layers.find(name);
    if (it != layers.end()) {
        it->second.drawables.clear();
    }
}

void RenderSystem::clearAllLayers() {
    for (auto& [name, layer] : layers) {
        layer.drawables.clear();
    }
}

void RenderSystem::addCustomDrawable(const std::string& layerName,
                                   std::function<void(sf::RenderTarget&)> drawFunction) {
    auto it = layers.find(layerName);
    if (it != layers.end()) {
        it->second.drawables.push_back(drawFunction);
    }
}

void RenderSystem::createPostProcessEffect(const std::string& name,
                                         const std::string& shaderPath,
                                         bool isFragmentShader) {
    PostProcessEffect effect;
    effect.shader = std::make_unique<sf::Shader>();
    
    if (isFragmentShader) {
        effect.shader->loadFromFile(shaderPath, sf::Shader::Fragment);
    } else {
        effect.shader->loadFromFile(shaderPath, sf::Shader::Vertex);
    }
    
    effect.enabled = true;
    postProcessEffects[name] = std::move(effect);
}

void RenderSystem::removePostProcessEffect(const std::string& name) {
    postProcessEffects.erase(name);
}

void RenderSystem::enablePostProcessEffect(const std::string& name, bool enable) {
    auto it = postProcessEffects.find(name);
    if (it != postProcessEffects.end()) {
        it->second.enabled = enable;
    }
}

void RenderSystem::attachPostProcessToLayer(const std::string& layerName,
                                          const std::string& effectName) {
    auto layerIt = layers.find(layerName);
    auto effectIt = postProcessEffects.find(effectName);
    
    if (layerIt != layers.end() && effectIt != postProcessEffects.end()) {
        layerIt->second.usePostProcess = true;
        layerIt->second.postProcessShaders.push_back(effectIt->second.shader.get());
    }
}

void RenderSystem::detachPostProcessFromLayer(const std::string& layerName,
                                            const std::string& effectName) {
    auto layerIt = layers.find(layerName);
    auto effectIt = postProcessEffects.find(effectName);
    
    if (layerIt != layers.end() && effectIt != postProcessEffects.end()) {
        auto& shaders = layerIt->second.postProcessShaders;
        shaders.erase(
            std::remove(shaders.begin(), shaders.end(), effectIt->second.shader.get()),
            shaders.end()
        );
        
        layerIt->second.usePostProcess = !shaders.empty();
    }
}

void RenderSystem::setView(const sf::View& view) {
    currentView = view;
}

void RenderSystem::setDefaultView() {
    currentView = defaultView;
}

const sf::View& RenderSystem::getView() const {
    return currentView;
}

const sf::View& RenderSystem::getDefaultView() const {
    return defaultView;
}

void RenderSystem::render(sf::RenderTarget& target) {
    // Render each layer
    for (const auto& [name, layer] : layers) {
        if (!layer.visible) continue;

        if (layer.usePostProcess) {
            // Clear layer texture
            layer.renderTexture->clear(sf::Color::Transparent);
            layer.renderTexture->setView(currentView);

            // Draw all drawables to layer texture
            for (const auto& drawable : layer.drawables) {
                drawable(*layer.renderTexture);
            }
            layer.renderTexture->display();

            // Apply post-processing
            if (!layer.postProcessShaders.empty()) {
                applyPostProcess(*layer.renderTexture, *intermediateTexture,
                               layer.postProcessShaders);
                
                // Draw processed result to target
                sf::Sprite sprite(intermediateTexture->getTexture());
                target.draw(sprite);
            } else {
                // Draw unprocessed layer directly
                sf::Sprite sprite(layer.renderTexture->getTexture());
                target.draw(sprite);
            }
        } else {
            // Draw directly to target without post-processing
            target.setView(currentView);
            for (const auto& drawable : layer.drawables) {
                drawable(target);
            }
        }
    }

    // Draw debug information if enabled
    if (debugDrawEnabled) {
        target.setView(currentView);
        for (const auto& debugDraw : debugDrawFunctions) {
            debugDraw(target);
        }
    }
}

void RenderSystem::renderLayer(const std::string& layerName, sf::RenderTarget& target) {
    auto it = layers.find(layerName);
    if (it != layers.end() && it->second.visible) {
        target.setView(currentView);
        for (const auto& drawable : it->second.drawables) {
            drawable(target);
        }
    }
}

void RenderSystem::enableDebugDraw(bool enable) {
    debugDrawEnabled = enable;
}

void RenderSystem::addDebugDraw(std::function<void(sf::RenderTarget&)> debugDrawFunction) {
    debugDrawFunctions.push_back(debugDrawFunction);
}

void RenderSystem::clearDebugDraw() {
    debugDrawFunctions.clear();
}

void RenderSystem::applyPostProcess(sf::RenderTexture& input,
                                  sf::RenderTexture& output,
                                  const std::vector<sf::Shader*>& shaders) {
    sf::Sprite sprite(input.getTexture());
    
    // Chain multiple post-process effects
    for (size_t i = 0; i < shaders.size(); ++i) {
        if (i < shaders.size() - 1) {
            // Intermediate step
            output.clear();
            output.draw(sprite, shaders[i]);
            output.display();
            sprite.setTexture(output.getTexture());
        } else {
            // Final step
            output.clear();
            output.draw(sprite, shaders[i]);
            output.display();
        }
    }
}

void RenderSystem::sortLayers() {
    // Create a vector of pairs for sorting
    std::vector<std::pair<std::string, int>> layerOrders;
    for (const auto& [name, layer] : layers) {
        layerOrders.emplace_back(name, layer.order);
    }

    // Sort by order
    std::sort(layerOrders.begin(), layerOrders.end(),
        [](const auto& a, const auto& b) { return a.second < b.second; });

    // Create new sorted map
    std::map<std::string, RenderLayer> sortedLayers;
    for (const auto& [name, order] : layerOrders) {
        sortedLayers[name] = std::move(layers.at(name));
    }

    // Replace old map with sorted one
    layers = std::move(sortedLayers);
}