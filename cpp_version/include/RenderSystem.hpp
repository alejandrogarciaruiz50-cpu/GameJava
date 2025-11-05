#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <map>
#include <string>
#include <functional>

class RenderSystem {
public:
    // Render Layer Definition
    struct RenderLayer {
        int order;
        bool visible;
        bool usePostProcess;
        std::vector<std::function<void(sf::RenderTarget&)>> drawables;
        std::unique_ptr<sf::RenderTexture> renderTexture;
        std::vector<sf::Shader*> postProcessShaders;
    };

    // Post-processing Effect
    struct PostProcessEffect {
        std::unique_ptr<sf::Shader> shader;
        bool enabled;
        std::function<void(sf::Shader*)> updateCallback;
    };

    static RenderSystem& getInstance() {
        static RenderSystem instance;
        return instance;
    }

    // Initialization
    void initialize(unsigned int windowWidth, unsigned int windowHeight);

    // Layer Management
    void createLayer(const std::string& name, int order);
    void removeLayer(const std::string& name);
    void setLayerOrder(const std::string& name, int order);
    void setLayerVisible(const std::string& name, bool visible);
    void clearLayer(const std::string& name);
    void clearAllLayers();

    // Drawing
    template<typename Drawable>
    void addToLayer(const std::string& layerName, const Drawable& drawable) {
        auto it = layers.find(layerName);
        if (it != layers.end()) {
            it->second.drawables.push_back(
                [drawable](sf::RenderTarget& target) {
                    target.draw(drawable);
                }
            );
        }
    }

    void addCustomDrawable(const std::string& layerName, 
                          std::function<void(sf::RenderTarget&)> drawFunction);

    // Post-processing
    void createPostProcessEffect(const std::string& name, const std::string& shaderPath,
                               bool isFragmentShader = true);
    void removePostProcessEffect(const std::string& name);
    void enablePostProcessEffect(const std::string& name, bool enable);
    void setPostProcessParameter(const std::string& effectName, const std::string& paramName,
                               const sf::Shader::CurrentTextureType& param);
    
    template<typename T>
    void setPostProcessParameter(const std::string& effectName, const std::string& paramName,
                               const T& param) {
        auto it = postProcessEffects.find(effectName);
        if (it != postProcessEffects.end() && it->second.shader) {
            it->second.shader->setUniform(paramName, param);
        }
    }

    void attachPostProcessToLayer(const std::string& layerName, const std::string& effectName);
    void detachPostProcessFromLayer(const std::string& layerName, const std::string& effectName);

    // Camera
    void setView(const sf::View& view);
    void setDefaultView();
    const sf::View& getView() const;
    const sf::View& getDefaultView() const;

    // Rendering
    void render(sf::RenderTarget& target);
    void renderLayer(const std::string& layerName, sf::RenderTarget& target);

    // Debug
    void enableDebugDraw(bool enable);
    void addDebugDraw(std::function<void(sf::RenderTarget&)> debugDrawFunction);
    void clearDebugDraw();

private:
    RenderSystem() : debugDrawEnabled(false) {}
    RenderSystem(const RenderSystem&) = delete;
    RenderSystem& operator=(const RenderSystem&) = delete;

    void applyPostProcess(sf::RenderTexture& input, sf::RenderTexture& output,
                         const std::vector<sf::Shader*>& shaders);
    void sortLayers();

    std::map<std::string, RenderLayer> layers;
    std::map<std::string, PostProcessEffect> postProcessEffects;
    std::vector<std::function<void(sf::RenderTarget&)>> debugDrawFunctions;

    sf::View currentView;
    sf::View defaultView;
    bool debugDrawEnabled;

    unsigned int screenWidth;
    unsigned int screenHeight;
    std::unique_ptr<sf::RenderTexture> intermediateTexture;
};