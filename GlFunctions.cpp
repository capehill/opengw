#include "GlFunctions.hpp"
//#include "Logger.hpp"

#include <SDL3/SDL.h>

#include <cstdio>

GlFunctions gl; // OpenGL function pointers

#define LOAD_FUNCTION(fn) \
	printf("Getting address of gl" #fn "\n"); \
	gl.gl ## fn = reinterpret_cast<GL_ ## fn ## _Func>(SDL_GL_GetProcAddress("gl" #fn)); \
	\
	if (gl.gl ## fn == nullptr) \
	{ \
		printf("Failed to get gl" #fn ": %s\n", SDL_GetError()); \
	} \
	\

// With SDL, must be called after OpenGL context has been created.
// bool loadModernFunctions()
// {
// 	LOAD_FUNCTION(ActiveTexture)
// 	LOAD_FUNCTION(AttachShader)
// 	LOAD_FUNCTION(BindAttribLocation)
// 	LOAD_FUNCTION(BindBuffer)
// 	LOAD_FUNCTION(BindVertexArray)
// 	LOAD_FUNCTION(BufferData)
// 	LOAD_FUNCTION(CreateProgram)
// 	LOAD_FUNCTION(CreateShader)
// 	LOAD_FUNCTION(CompileShader)
// 	LOAD_FUNCTION(DeleteBuffers)
// 	LOAD_FUNCTION(DeleteProgram)
// 	LOAD_FUNCTION(DeleteShader)
// 	LOAD_FUNCTION(DeleteVertexArrays)
// 	LOAD_FUNCTION(EnableVertexAttribArray)
// 	LOAD_FUNCTION(GenBuffers)
// 	LOAD_FUNCTION(GenVertexArrays)
// 	LOAD_FUNCTION(GetProgramiv)
// 	LOAD_FUNCTION(GetProgramInfoLog)
// 	LOAD_FUNCTION(GetShaderiv)
// 	LOAD_FUNCTION(GetShaderInfoLog)
// 	LOAD_FUNCTION(GetUniformLocation)
// 	LOAD_FUNCTION(LinkProgram)
// 	LOAD_FUNCTION(ShaderSource)
// 	LOAD_FUNCTION(UseProgram)
// 	LOAD_FUNCTION(Uniform1i)
// 	LOAD_FUNCTION(Uniform4f)
// 	LOAD_FUNCTION(UniformMatrix4fv)
// 	LOAD_FUNCTION(VertexAttribPointer)

//     gl.hasVAOs = gl.glGenVertexArrays && gl.glBindVertexArray && gl.glDeleteVertexArrays;

//     gl.hasVBOs = gl.glBindBuffer && gl.glBufferData && gl.glDeleteBuffers && gl.glGenBuffers;

//     gl.hasShaders = gl.glAttachShader && gl.glBindAttribLocation &&
//                     gl.glCreateProgram && gl.glCreateShader && gl.glCompileShader &&
//                     gl.glDeleteProgram && gl.glDeleteShader && gl.glGetProgramiv &&
//                     gl.glGetProgramInfoLog && gl.glGetShaderiv && gl.glGetShaderInfoLog &&
//                     gl.glGetUniformLocation && gl.glLinkProgram && gl.glShaderSource &&
//                     gl.glUseProgram && gl.glUniform1i && gl.glUniform4f && gl.glUniformMatrix4fv &&
//                     gl.glVertexAttribPointer && gl.glEnableVertexAttribArray;

// 	const bool modernFunctionsLoaded = gl.hasVBOs && gl.hasShaders && gl.glActiveTexture;

// 	printf("Modern OpenGL function available: %s\n", modernFunctionsLoaded ? "YES" : "NO");
//     printf("Vertex Array Objects available: %s\n", gl.hasVAOs ? "YES" : "NO");

// 	return modernFunctionsLoaded;
// }

// TODO: error handling
//
bool loadLegacyFunctions()
{
    LOAD_FUNCTION(Begin)
	LOAD_FUNCTION(Color4f)
	LOAD_FUNCTION(ColorPointer)
	LOAD_FUNCTION(DisableClientState)
	LOAD_FUNCTION(EnableClientState)
	LOAD_FUNCTION(End)
	LOAD_FUNCTION(Frustum)
	LOAD_FUNCTION(GetTexImage)
	LOAD_FUNCTION(LoadIdentity)
	LOAD_FUNCTION(MatrixMode)
	LOAD_FUNCTION(Ortho)
	LOAD_FUNCTION(PointSize)
	LOAD_FUNCTION(PopMatrix)
	LOAD_FUNCTION(PushMatrix)
	LOAD_FUNCTION(TexCoord2d)
	LOAD_FUNCTION(TexCoord2f)
	// LOAD_FUNCTION(TexCoordPointer)
	LOAD_FUNCTION(TexEnvf)
	LOAD_FUNCTION(Translatef)
	LOAD_FUNCTION(Vertex2d)
	LOAD_FUNCTION(Vertex3d)
	LOAD_FUNCTION(Vertex3f)
	LOAD_FUNCTION(VertexPointer)

    gl.hasLegacy = gl.glBegin && gl.glColor4f && gl.glColorPointer &&
                   gl.glDisableClientState && gl.glEnableClientState && gl.glEnd &&
                   gl.glFrustum && gl.glGetTexImage && gl.glLoadIdentity &&
                   gl.glMatrixMode && gl.glOrtho && gl.glPointSize &&
                   gl.glPopMatrix && gl.glPushMatrix && gl.glTexCoord2d &&
                   gl.glTexCoord2f && gl.glTexEnvf && gl.glTranslatef &&
                   gl.glVertex2d && gl.glVertex3d && gl.glVertex3f &&
                   gl.glVertexPointer;

	printf("Legacy OpenGL function available: %s\n", gl.hasLegacy ? "YES" : "NO");

	return gl.hasLegacy;
}

bool loadCommonFunctions()
{
	LOAD_FUNCTION(BindTexture)
	LOAD_FUNCTION(BlendFunc)
	LOAD_FUNCTION(Clear)
	LOAD_FUNCTION(ClearColor)
	LOAD_FUNCTION(CopyTexImage2D)
	LOAD_FUNCTION(DeleteTextures)
	LOAD_FUNCTION(Disable)
	LOAD_FUNCTION(DrawElements)
	LOAD_FUNCTION(Enable)
	LOAD_FUNCTION(GenTextures)
	// LOAD_FUNCTION(GetError)
	LOAD_FUNCTION(GetIntegerv)
	LOAD_FUNCTION(GetString)
	LOAD_FUNCTION(LineWidth)
	// LOAD_FUNCTION(LockArraysEXT)
	LOAD_FUNCTION(TexImage2D)
	LOAD_FUNCTION(TexParameteri)
	LOAD_FUNCTION(TexSubImage2D)
	// LOAD_FUNCTION(UnlockArraysEXT)
	LOAD_FUNCTION(Viewport)

    gl.hasCommon = gl.glBindTexture && gl.glBlendFunc && gl.glClear &&
                   gl.glClearColor && gl.glCopyTexImage2D && gl.glDeleteTextures &&
                   gl.glDisable && gl.glDrawElements && gl.glEnable &&
                   gl.glGenTextures && gl.glGetIntegerv && gl.glGetString &&
                   gl.glLineWidth && gl.glTexImage2D && gl.glTexParameteri &&
                   gl.glTexSubImage2D && gl.glViewport;

    // gl.hasCVAs = gl.glLockArraysEXT && gl.glUnlockArraysEXT;

	printf("Common OpenGL function available: %s\n", gl.hasCommon ? "YES" : "NO");
    // printf("Compiled Vertex Arrays available: %s\n", gl.hasCVAs ? "YES" : "NO");

	return gl.hasCommon;
}
