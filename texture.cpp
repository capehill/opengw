#include "GlFunctions.hpp"
#include "texture.hpp"
#include "lodepng.h"

#include <SDL3/SDL.h>

#include <string>

texture::texture(void)
{
    mWidth = 0;
    mHeight = 0;
    mTextureId = 0;
    mLoaded = false;
}

texture::~texture(void)
{
}

void texture::load(const char* filename)
{
    mLoaded = true;

    const char* base = SDL_GetBasePath();
    const std::string path = std::string(base ? base : "") + filename;

    // Load file and decode image.
    static std::vector<unsigned char> image;

    unsigned error = lodepng::decode(image, mWidth, mHeight, path.c_str());

    // If there's an error, display it.
    if (error != 0) {
        printf("texture::load(%s) error: %s\n", path.c_str(), lodepng_error_text(error));
        return;
    }

    gl.glGenTextures(1, &mTextureId);
    gl.glBindTexture(GL_TEXTURE_2D, mTextureId);
    gl.glTexImage2D(GL_TEXTURE_2D, 0, 4, mWidth, mHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, &image[0]);

    gl.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    gl.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    gl.glBindTexture(GL_TEXTURE_2D, 0);

    image.clear();
}

void texture::draw(float x, float y, float width, float height)
{
    // Glowy blending effect
    gl.glDisable(GL_DEPTH_TEST);
    gl.glEnable(GL_BLEND);
    gl.glBlendFunc(GL_SRC_ALPHA, GL_ONE);

    // Enable the texture for OpenGL
    gl.glEnable(GL_TEXTURE_2D);
    gl.glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    gl.glBindTexture(GL_TEXTURE_2D, mTextureId);

    gl.glColor4f(1, 1, 1, 1);

    gl.glBegin(GL_QUADS);
    gl.glTexCoord2d(0, 1);
    gl.glVertex2d(x - (width / 2), y - (height / 2));
    gl.glTexCoord2d(1, 1);
    gl.glVertex2d(x + (width / 2), y - (height / 2));
    gl.glTexCoord2d(1, 0);
    gl.glVertex2d(x + (width / 2), y + (height / 2));
    gl.glTexCoord2d(0, 0);
    gl.glVertex2d(x - (width / 2), y + (height / 2));
    gl.glEnd();

    gl.glBindTexture(GL_TEXTURE_2D, 0);

    gl.glDisable(GL_TEXTURE_2D);

    gl.glEnable(GL_BLEND);
    gl.glBlendFunc(GL_SRC_ALPHA, GL_ONE);
}

void texture::bind()
{
    gl.glEnable(GL_TEXTURE_2D);
    gl.glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    gl.glBindTexture(GL_TEXTURE_2D, mTextureId);
}

void texture::unbind()
{
    gl.glBindTexture(GL_TEXTURE_2D, 0);
    gl.glDisable(GL_TEXTURE_2D);
}
