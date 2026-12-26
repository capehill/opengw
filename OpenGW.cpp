#include "controls.hpp"
#include "game.hpp"
#include "scene.hpp"
#include "settings.hpp"
#include "blur.hpp"
#include "sincos.hpp"

#include <SDL3/SDL_opengl.h>
#include <cstdlib>

#ifdef __APPLE__
#include <OpenGL/glu.h>
#else
#include <GL/glu.h>
#endif

#include <SDL3/SDL.h>

#include <cstdio>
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

static bool OGLCreate()
{
    context = SDL_GL_CreateContext(window);

    if (context == nullptr) {
        printf("SDL_GL_CreateContext failed: %s\n", SDL_GetError());
        return false;
    }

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
    glDeleteTextures(1, &texOffscreen);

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
    glGenTextures(1, &texOffscreen);
    glBindTexture(GL_TEXTURE_2D, texOffscreen);

    glTexImage2D(GL_TEXTURE_2D, 0, 3, blurBufferWidth, blurBufferHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, colorBits.data());
    gluBuild2DMipmaps(GL_TEXTURE_2D, 3, blurBufferWidth, blurBufferHeight, GL_RGB, GL_UNSIGNED_BYTE, colorBits.data());

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, 0);
}

static void drawOffscreens()
{
    int viewport[4];
    glGetIntegerv(GL_VIEWPORT, (int*)viewport);

    if (settings::get().mEnableGlow) {
        // Draw to the blur texture
        {
            glViewport(0, 0, blurBufferWidth, blurBufferHeight);

            oglScene->draw(scene::RENDERPASS_BLUR);

            // Transfer image to the blur texture
            glBindTexture(GL_TEXTURE_2D, texOffscreen);
            glCopyTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 0, 0, blurBufferWidth, blurBufferHeight, 0);
            glBindTexture(GL_TEXTURE_2D, 0);
        }
    }

    // Draw the scene normally
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
    oglScene->draw(scene::RENDERPASS_PRIMARY);

    if (settings::get().mEnableGlow) {
        ////////////////////////////////////////////////
        // Do blur

        // Bind the blur texture and copy the screen bits to it
        glBindTexture(GL_TEXTURE_2D, texOffscreen);
        glGetTexImage(GL_TEXTURE_2D, 0, GL_RGB, GL_UNSIGNED_BYTE, blurBuffer.data());

        const int blurRadius = (game::mGameMode == game::GAMEMODE_ATTRACT || game::mGameMode == game::GAMEMODE_CREDITED) ? 8 : 4;

        superFastBlur(blurBuffer.data(), blurBufferWidth, blurBufferHeight, blurRadius);
        superFastBlur(blurBuffer.data(), blurBufferWidth, blurBufferHeight, blurRadius);

        // Bind the blur result back to our texture
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, blurBufferWidth, blurBufferHeight, GL_RGB, GL_UNSIGNED_BYTE, blurBuffer.data());

        ////////////////////////////////////////////////
        // Draw the blur texture on top of the existing scene

        // Glowy blending effect
        glDisable(GL_DEPTH_TEST);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);

        glEnable(GL_TEXTURE_2D);
        glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

        glColor4f(1, 1, 1, 1);

        // Draw it on the screen
        glBegin(GL_QUADS);
        glTexCoord2d(0.0, 0.0);
        glVertex2d(-1.0, -1.0);
        glTexCoord2d(1.0, 0.0);
        glVertex2d(1.0, -1.0);
        glTexCoord2d(1.0, 1.0);
        glVertex2d(1.0, 1.0);
        glTexCoord2d(0.0, 1.0);
        glVertex2d(-1.0, 1.0);
        if (game::mGameMode == game::GAMEMODE_ATTRACT || game::mGameMode == game::GAMEMODE_CREDITED) {
            glTexCoord2d(0.0, 0.0);
            glVertex2d(-1.0, -1.0);
            glTexCoord2d(1.0, 0.0);
            glVertex2d(1.0, -1.0);
            glTexCoord2d(1.0, 1.0);
            glVertex2d(1.0, 1.0);
            glTexCoord2d(0.0, 1.0);
            glVertex2d(-1.0, 1.0);
        }
        glEnd();

        glBindTexture(GL_TEXTURE_2D, 0);
        glDisable(GL_TEXTURE_2D);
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
