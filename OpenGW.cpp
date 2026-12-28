#include "GlFunctions.hpp"
#include "controls.hpp"
#include "game.hpp"
#include "scene.hpp"
#include "settings.hpp"
#include "blur.hpp"
#include "sincos.hpp"

#include <SDL3/SDL.h>

#include <cstdio>
#include <cstdlib>
#include <memory>

// declare image buffers
#ifdef __amigaos4__
// MiniGL / Warp3D requires power of two size
static constexpr int blurBufferWidth = 256;
static constexpr int blurBufferHeight = 256;
#else
static constexpr int blurBufferWidth = 500;
static constexpr int blurBufferHeight = 250;
#endif

static std::vector<ColorRGB> blurBuffer(blurBufferWidth * blurBufferHeight);

static SDL_Window* window;
static SDL_GLContext context;

static bool OGLCreate();
static void OGLDestroy();
static void OGLSize(int cx, int cy);

std::unique_ptr<scene> oglScene;

// our OpenGL texture handles
static unsigned int texOffscreen;

static void createOffscreens();
static void drawOffscreens();
static void run();

static int mWidth, mHeight;

static double fpsTime;
static int frameCount;
static int fps;

const bool* keyboardState;

static bool handleEvents()
{
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
        case SDL_EVENT_QUIT:
            printf("Quit\n");
            return false;
        case SDL_EVENT_WINDOW_RESIZED:
            // printf("%d %d\n", e.window.data1, e.window.data2);
            OGLSize(e.window.data1, e.window.data2);
            break;
        case SDL_EVENT_GAMEPAD_ADDED:
            theGame->mControls->handleGamepadAdded(e.gdevice.which);
            break;
        case SDL_EVENT_GAMEPAD_REMOVED:
            theGame->mControls->handleGamepadRemoved(e.gdevice.which);
            break;
        }
    }

    keyboardState = SDL_GetKeyboardState(nullptr);
    return true;
}

int main(int /*argc*/, char** /*argv*/)
{
    int status = EXIT_SUCCESS;

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_JOYSTICK | SDL_INIT_GAMEPAD)) {
        printf("SDL_Init failed: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

#ifdef __amigaos4__
    // MiniGL
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
#endif

    Uint32 flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_OPENGL;
    if (0) {
        flags |= SDL_WINDOW_FULLSCREEN;
    }

    window = SDL_CreateWindow("OpenGL SDL3",
                              settings::get().displayWidth, settings::get().displayHeight, flags);

    if (!window) {
        printf("Failed to create window: %s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    srand(SDL_GetTicks());
    make_sin_cos_tables();
    oglScene = std::make_unique<scene>();

    if (OGLCreate()) {
        run();
        OGLDestroy();
    } else {
        status = EXIT_FAILURE;
    }

    oglScene.reset();

    SDL_DestroyWindow(window);
    SDL_Quit();

    return status;
}

static void logGLString(const char* name, GLenum id)
{
    const GLubyte* value = gl.glGetString(id);
    printf("%s: %s\n", name, value ? reinterpret_cast<const char*>(value) : "unknown");
}

static bool OGLCreate()
{
    context = SDL_GL_CreateContext(window);

    if (context == nullptr) {
        printf("SDL_GL_CreateContext failed: %s\n", SDL_GetError());
        return false;
    }

    if (!loadCommonFunctions() || !loadLegacyFunctions()) {
        printf("Required OpenGL functions are missing\n");
        SDL_GL_DestroyContext(context);
        return false;
    }

    logGLString("GL version", GL_VERSION);
    logGLString("GL renderer", GL_RENDERER);
    logGLString("GL vendor", GL_VENDOR);

    OGLSize(settings::get().displayWidth, settings::get().displayHeight);

    // Do stuff with the context here if needed...
    createOffscreens();

    if (!SDL_GL_SetSwapInterval(settings::get().mVsync ? 1 : 0)) {
        printf("SDL_GL_SetSwapInterval failed: %s\n", SDL_GetError());
    }

    if (!SDL_GL_MakeCurrent(window, context)) {
        printf("SDL_GL_MakeCurrent failed: %s\n", SDL_GetError());
    }

    return true;
}

static void OGLDestroy()
{
    gl.glDeleteTextures(1, &texOffscreen);

    SDL_GL_MakeCurrent(nullptr, nullptr);
    SDL_GL_DestroyContext(context);
}

static void OGLSize(int cx, int cy)
{
    oglScene->size(cx, cy);
    mWidth = cx;
    mHeight = cy;
}

static void createOffscreens()
{
    std::vector<char> colorBits(blurBufferWidth * blurBufferHeight * 3);

    // texture creation..
    gl.glGenTextures(1, &texOffscreen);
    gl.glBindTexture(GL_TEXTURE_2D, texOffscreen);

    gl.glTexImage2D(GL_TEXTURE_2D, 0, 3, blurBufferWidth, blurBufferHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, colorBits.data());

    gl.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    gl.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    gl.glBindTexture(GL_TEXTURE_2D, 0);
}

static void drawOffscreens()
{
    int viewport[4];
    gl.glGetIntegerv(GL_VIEWPORT, (int*)viewport);

    if (settings::get().mEnableGlow) {
        // Draw to the blur texture
        {
            gl.glViewport(0, 0, blurBufferWidth, blurBufferHeight);

            oglScene->draw(scene::RENDERPASS_BLUR);

            // Transfer image to the blur texture
            gl.glBindTexture(GL_TEXTURE_2D, texOffscreen);
            gl.glCopyTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 0, 0, blurBufferWidth, blurBufferHeight, 0);
            gl.glBindTexture(GL_TEXTURE_2D, 0);
        }
    }

    // Draw the scene normally
    gl.glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
    oglScene->draw(scene::RENDERPASS_PRIMARY);

    if (settings::get().mEnableGlow) {
        ////////////////////////////////////////////////
        // Do blur

        // Bind the blur texture and copy the screen bits to it
        gl.glBindTexture(GL_TEXTURE_2D, texOffscreen);
        gl.glGetTexImage(GL_TEXTURE_2D, 0, GL_RGB, GL_UNSIGNED_BYTE, blurBuffer.data());

        const int blurRadius = (game::mGameMode == game::GAMEMODE_ATTRACT || game::mGameMode == game::GAMEMODE_CREDITED) ? 8 : 4;

        superFastBlur(blurBuffer.data(), blurBufferWidth, blurBufferHeight, blurRadius);
        superFastBlur(blurBuffer.data(), blurBufferWidth, blurBufferHeight, blurRadius);

        // Bind the blur result back to our texture
        gl.glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, blurBufferWidth, blurBufferHeight, GL_RGB, GL_UNSIGNED_BYTE, blurBuffer.data());

        ////////////////////////////////////////////////
        // Draw the blur texture on top of the existing scene

        // Glowy blending effect
        gl.glDisable(GL_DEPTH_TEST);
        gl.glEnable(GL_BLEND);
        gl.glBlendFunc(GL_SRC_ALPHA, GL_ONE);

        gl.glEnable(GL_TEXTURE_2D);
        gl.glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

        gl.glColor4f(1, 1, 1, 1);

        // Draw it on the screen
        gl.glBegin(GL_QUADS);
        gl.glTexCoord2d(0.0, 0.0);
        gl.glVertex2d(-1.0, -1.0);
        gl.glTexCoord2d(1.0, 0.0);
        gl.glVertex2d(1.0, -1.0);
        gl.glTexCoord2d(1.0, 1.0);
        gl.glVertex2d(1.0, 1.0);
        gl.glTexCoord2d(0.0, 1.0);
        gl.glVertex2d(-1.0, 1.0);
        if (game::mGameMode == game::GAMEMODE_ATTRACT || game::mGameMode == game::GAMEMODE_CREDITED) {
            gl.glTexCoord2d(0.0, 0.0);
            gl.glVertex2d(-1.0, -1.0);
            gl.glTexCoord2d(1.0, 0.0);
            gl.glVertex2d(1.0, -1.0);
            gl.glTexCoord2d(1.0, 1.0);
            gl.glVertex2d(1.0, 1.0);
            gl.glTexCoord2d(0.0, 1.0);
            gl.glVertex2d(-1.0, 1.0);
        }
        gl.glEnd();

        gl.glBindTexture(GL_TEXTURE_2D, 0);
        gl.glDisable(GL_TEXTURE_2D);
    }
}

static void updateFps(double now)
{
    ++frameCount;

    if ((now - fpsTime) > 1.0) {
        fpsTime = now;
        fps = (fps + frameCount) / 2;
        frameCount = 0;

        char buf[32];
        snprintf(buf, sizeof(buf), "OpenGW SDL3 - FPS %d", fps);
        SDL_SetWindowTitle(window, buf);
    }
}

static void run()
{
    constexpr double logicRate = 60.0;
    const Uint64 frequency = SDL_GetPerformanceFrequency();
    const Uint64 logicTicks = frequency / logicRate;
    Uint64 lastLogicUpdate = SDL_GetPerformanceCounter();

    bool running = true;

    while (running) {
        const Uint64 now = SDL_GetPerformanceCounter();

        while ((now - lastLogicUpdate) >= logicTicks) {
            lastLogicUpdate += logicTicks;
            if (!handleEvents()) {
                running = false;
                break;
            }

            oglScene->run();
        }

        drawOffscreens();

        SDL_GL_SwapWindow(window);
        updateFps(now / static_cast<double>(frequency));
    }
}
