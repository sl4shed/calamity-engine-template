#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL_main.h>
#include "backend/services/engine.hpp"
#include "backend/core/node/node.hpp"
#include "backend/core/definitions.hpp"
#include "backend/services/input/input.hpp"
#include "backend/services/audio.hpp"
#include "backend/services/graphics/graphics.hpp"
#include "backend/services/graphics/definitions.hpp"
#include "backend/utils/logger.hpp"
#include "backend/services/services.hpp"
#include "backend/services/physics/physics.hpp"
#include "backend/core/node/components.hpp"
#include "backend/core/ui/definitions.hpp"
#include "backend/core/ui/label.hpp"

#ifdef EMSCRIPTEN
#include <emscripten.h>
#endif

#ifdef PSP
// If you want PSP support you have to define the PSP module info.
#include <pspuser.h>
#include <pspctrl.h>
#include <pspdisplay.h>
#include <pspgu.h>
PSP_MODULE_INFO("Calamity Project Template", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);
#endif

static Physics physics = Physics({0, 9.81f});
static Engine engine = Engine("Calamity Project Template");
static Graphics* graphics = nullptr;
static Input* input;
static InputRegistry* inputRegistry;
static Audio* audio;

// Generally, this is all that should be in the loop function!
SDL_AppResult SDL_AppIterate(void *appstate)
{
    engine.update();
    engine.render(*graphics);
    return SDL_APP_CONTINUE;
}

// engine.exit() shuts down all services gracefully
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    engine.exit();
}

// Pass any events onto the input service
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    return input->processInput(event);
}

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv) {
    // Initialize services and register services
    Logger::init();

    auto window = std::make_shared<Window>("Calamity Project Template", Rect{{0, 0}, {480, 272}}); // 480x272 is the resolution of the Sony PSP
    engine.appendWindow(window);
    graphics = new Graphics();
    input = new Input();
    inputRegistry = new InputRegistry();
    audio = new Audio();

    Services::init(graphics, &physics, &engine, input, inputRegistry, audio);

    //////////////////////////////////////////////////////////////////////////////////

    // Camera node
    std::shared_ptr<Node> cameraNode = std::make_shared<Node>("cameraNode");
    std::shared_ptr<Camera> camera = std::make_shared<Camera>();
    cameraNode->addComponent(camera);

    // Example animated sprite node
    std::shared_ptr<Node> node = std::make_shared<Node>();
    std::shared_ptr<AnimatedSprite> sprite = std::make_shared<AnimatedSprite>(window);

    // Create an animation with the name "test" that renders at 2 FPS, has the size of 128x128 pixels, loops, auto plays when the sprite is initialized and uses pixel art texture scaling.
    Animation anim = Animation("test", 5, {128, 128}, true, true);
    anim.textureScaling = TextureScaling::PIXELART;
    anim.texturePath = "res://assets/frames.png";
    anim.addFrames( // Frames are really just a source rect that is applied to the sprite
        Frame({{0,   0}, {32, 32}}),
        Frame({{32,  0}, {32, 32}}),
        Frame({{64,  0}, {32, 32}}),
        Frame({{96,  0}, {32, 32}}),
        Frame({{128, 0}, {32, 32}})
    );
    sprite->addAnimation(anim);
    node->addComponent(sprite);

    // Add all the nodes to the engine root and initialize the engine

    window->root->addChild(cameraNode);
    window->root->addChild(node);
    engine.initialize(); // it is important to do this AFTER adding nodes to the root node.

    return SDL_APP_CONTINUE;
}
