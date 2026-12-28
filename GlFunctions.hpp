// OpenGL function loader system.

#pragma once

#include <SDL3/SDL_opengl.h>

using GL_Begin_Func = void (APIENTRY *)(GLenum);
using GL_BindTexture_Func = void (APIENTRY *)(GLenum, GLuint);
using GL_BlendFunc_Func = void (APIENTRY *)(GLenum, GLenum);
using GL_Clear_Func = void (APIENTRY *)(GLbitfield);
using GL_ClearColor_Func = void (APIENTRY *)(GLfloat, GLfloat, GLfloat, GLfloat);
using GL_Color4f_Func = void (APIENTRY *)(GLfloat, GLfloat, GLfloat, GLfloat);
using GL_DeleteTextures_Func = void (APIENTRY *)(GLsizei, const GLuint *);
using GL_Disable_Func = void (APIENTRY *)(GLenum);
using GL_DrawElements_Func = void (APIENTRY *)(GLenum, GLsizei, GLenum, const GLvoid *);
using GL_Enable_Func = void (APIENTRY *)(GLenum);
using GL_EnableClientState_Func = void (APIENTRY *)(GLenum);
using GL_End_Func = void (APIENTRY *)(void);
using GL_GenTextures_Func = void (APIENTRY *)(GLsizei, GLuint *);
// using GL_GetError_Func = GLenum (APIENTRY *)(void);
// using GL_GetString_Func = const GLubyte* (APIENTRY *)(GLenum);
using GL_LoadIdentity_Func = void (APIENTRY *)(void);
using GL_MatrixMode_Func = void (APIENTRY *)(GLenum);
using GL_Ortho_Func = void (APIENTRY *)(GLdouble, GLdouble, GLdouble, GLdouble, GLdouble, GLdouble);
// using GL_TexCoordPointer_Func = void (APIENTRY *)(GLint, GLenum, GLsizei, const GLvoid *);
using GL_TexImage2D_Func = void (APIENTRY *)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const GLvoid *);
using GL_TexParameteri_Func = void (APIENTRY *)(GLenum, GLenum, GLint);
using GL_VertexPointer_Func = void (APIENTRY *)(GLint, GLenum, GLsizei, const GLvoid *);
using GL_ColorPointer_Func = void (APIENTRY *)(GLint, GLenum, GLsizei, const GLvoid *);
using GL_Viewport_Func = void (APIENTRY *)(GLint, GLint, GLsizei, GLsizei);
using GL_Frustum_Func = void (APIENTRY *)(GLdouble left,  GLdouble right,  GLdouble bottom,  GLdouble top,  GLdouble nearVal,  GLdouble farVal);
using GL_CopyTexImage2D_Func = void (APIENTRY *)(GLenum, GLint, GLenum, GLint, GLint, GLsizei, GLsizei, GLint);
using GL_DisableClientState_Func = void (APIENTRY *)(GLenum);
using GL_GetIntegerv_Func = void (APIENTRY *)(GLenum, GLint *);
using GL_GetTexImage_Func = void (APIENTRY *)(GLenum, GLint, GLenum, GLenum, GLvoid *);
using GL_LineWidth_Func = void (APIENTRY *)(GLfloat);
using GL_PointSize_Func = void (APIENTRY *)(GLfloat);
using GL_PopMatrix_Func = void (APIENTRY *)(void);
using GL_PushMatrix_Func = void (APIENTRY *)(void);
using GL_TexCoord2d_Func = void (APIENTRY *)(GLdouble, GLdouble);
using GL_TexCoord2f_Func = void (APIENTRY *)(GLfloat, GLfloat);
using GL_TexEnvf_Func = void (APIENTRY *)(GLenum, GLenum, GLfloat);
using GL_TexSubImage2D_Func = void (APIENTRY *)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const GLvoid *);
using GL_Translatef_Func = void (APIENTRY *)(GLfloat, GLfloat, GLfloat);
using GL_Vertex2d_Func = void (APIENTRY *)(GLdouble, GLdouble);
using GL_Vertex3d_Func = void (APIENTRY *)(GLdouble, GLdouble, GLdouble);
using GL_Vertex3f_Func = void (APIENTRY *)(GLfloat, GLfloat, GLfloat);

// GLuint glCreateShader(GLenum shaderType)
// using GL_CreateShader_Func = GLuint (APIENTRY *)(GLenum);

// void glShaderSource(GLuint  shader,  GLsizei  count,  const GLchar ** string,  const GLint * length);
// using GL_ShaderSource_Func = void (APIENTRY *)(GLuint, GLsizei, const GLchar **, const GLint *);

// void glCompileShader(GLuint shader);
// using GL_CompileShader_Func = void (APIENTRY *)(GLuint);

// void glGetShaderiv(GLuint  shader,  GLenum  pname,  GLint * params);
// using GL_GetShaderiv_Func = void (APIENTRY *)(GLuint, GLenum, GLint *);

// void glGetShaderInfoLog(GLuint  shader,  GLsizei  maxLength,  GLsizei * length,  GLchar * infoLog);
// using GL_GetShaderInfoLog_Func = void (APIENTRY *)(GLuint, GLsizei, GLsizei *, GLchar *);

// void glDeleteShader(GLuint shader);
// using GL_DeleteShader_Func = void (APIENTRY *)(GLuint);

// GLuint glCreateProgram(void);
// using GL_CreateProgram_Func = GLuint (APIENTRY *)(void);

// void glAttachShader(GLuint  program,  GLuint  shader);
// using GL_AttachShader_Func = void (APIENTRY *)(GLuint, GLuint);

// void glBindAttribLocation(GLuint  program,  GLuint  index,  const GLchar * name);
// using GL_BindAttribLocation_Func = void (APIENTRY *)(GLuint, GLuint, const GLchar *);

// void glLinkProgram(GLuint program);
// using GL_LinkProgram_Func = void (APIENTRY *)(GLuint);

// void glGetProgramiv(GLuint  program,  GLenum  pname,  GLint * params);
// using GL_GetProgramiv_Func = void (APIENTRY *)(GLuint, GLenum, GLint *);

// void glGetProgramInfoLog(GLuint  program,  GLsizei  maxLength,  GLsizei * length,  GLchar * infoLog);
// using GL_GetProgramInfoLog_Func = void (APIENTRY *)(GLuint, GLsizei, GLsizei *, GLchar *);

// void glDeleteProgram(GLuint program);
// using GL_DeleteProgram_Func = void (APIENTRY *)(GLuint);

// void glUseProgram(GLuint program);
// using GL_UseProgram_Func = void (APIENTRY *)(GLuint);

// void glVertexAttribPointer(GLuint  index,  GLint  size,  GLenum  type,  GLboolean  normalized,  GLsizei  stride,  const GLvoid *  pointer);
// using GL_VertexAttribPointer_Func = void (APIENTRY *)(GLuint, GLint, GLenum, GLboolean, GLsizei, const GLvoid *);

// void glEnableVertexAttribArray(GLuint  index);
// using GL_EnableVertexAttribArray_Func = void (APIENTRY *)(GLuint);

// void glUniformMatrix4fv(GLint location,  GLsizei count,  GLboolean transpose,  const GLfloat *value);
// using GL_UniformMatrix4fv_Func = void (APIENTRY *)(GLint, GLsizei, GLboolean, const GLfloat *);

// GLint glGetUniformLocation(GLuint program, const GLchar *name);
// using GL_GetUniformLocation_Func = GLint (APIENTRY *)(GLuint, const GLchar *);

// void glUniform4f(GLint location,  GLfloat v0,  GLfloat v1,  GLfloat v2,  GLfloat v3);
// using GL_Uniform4f_Func = void (APIENTRY *)(GLint, GLfloat, GLfloat, GLfloat, GLfloat);

// void glActiveTexture(GLenum texture);
// using GL_ActiveTexture_Func = void (GLAPIENTRY *)(GLenum);

// void glUniform1i(GLint location, GLint v0);
// using GL_Uniform1i_Func = void (APIENTRY *)(GLint, GLint);

// using GL_GenBuffers_Func = void (APIENTRY *)(GLsizei, GLuint *);
// using GL_BindBuffer_Func = void (APIENTRY *)(GLenum, GLuint);
// using GL_BufferData_Func = void (APIENTRY *)(GLenum, GLsizeiptr, const void *, GLenum);
// using GL_DeleteBuffers_Func = void (APIENTRY *)(GLsizei, GLuint *);

// using GL_LockArraysEXT_Func = void (APIENTRY *)(GLint, GLsizei);
// using GL_UnlockArraysEXT_Func = void (APIENTRY *)(void);

// using GL_GenVertexArrays_Func = void (APIENTRY *)(GLsizei, GLuint *);
// using GL_BindVertexArray_Func = void (APIENTRY *)(GLuint);
// using GL_DeleteVertexArrays_Func = void (APIENTRY *)(GLsizei, const GLuint *);

// extern bool loadModernFunctions();
extern bool loadLegacyFunctions();
extern bool loadCommonFunctions();

struct GlFunctions
{
	// Legacy (fixed-function)
	GL_Begin_Func glBegin;
	GL_Color4f_Func glColor4f;
	GL_ColorPointer_Func glColorPointer;
	GL_DisableClientState_Func glDisableClientState;
	GL_EnableClientState_Func glEnableClientState;
	GL_End_Func glEnd;
	GL_Frustum_Func glFrustum;
	GL_GetTexImage_Func glGetTexImage;
	GL_LoadIdentity_Func glLoadIdentity;
	GL_MatrixMode_Func glMatrixMode;
	GL_Ortho_Func glOrtho;
	GL_PointSize_Func glPointSize;
	GL_PopMatrix_Func glPopMatrix;
	GL_PushMatrix_Func glPushMatrix;
	GL_TexCoord2d_Func glTexCoord2d;
	GL_TexCoord2f_Func glTexCoord2f;
	// GL_TexCoordPointer_Func glTexCoordPointer;
	GL_TexEnvf_Func glTexEnvf;
	GL_Translatef_Func glTranslatef;
	GL_Vertex2d_Func glVertex2d;
	GL_Vertex3d_Func glVertex3d;
	GL_Vertex3f_Func glVertex3f;
	GL_VertexPointer_Func glVertexPointer;

	// Common
	GL_BindTexture_Func glBindTexture;
	GL_BlendFunc_Func glBlendFunc;
	GL_Clear_Func glClear;
	GL_ClearColor_Func glClearColor;
	GL_CopyTexImage2D_Func glCopyTexImage2D;
	GL_DeleteTextures_Func glDeleteTextures;
	GL_Disable_Func glDisable;
	GL_DrawElements_Func glDrawElements;
	GL_Enable_Func glEnable;
	GL_GenTextures_Func glGenTextures;
	// GL_GetError_Func glGetError;
	GL_GetIntegerv_Func glGetIntegerv;
	// GL_GetString_Func glGetString;
	GL_LineWidth_Func glLineWidth;
	// GL_LockArraysEXT_Func glLockArraysEXT;
	GL_TexImage2D_Func glTexImage2D;
	GL_TexParameteri_Func glTexParameteri;
	GL_TexSubImage2D_Func glTexSubImage2D;
	// GL_UnlockArraysEXT_Func glUnlockArraysEXT;
	GL_Viewport_Func glViewport;

	// Modern
	// GL_ActiveTexture_Func glActiveTexture;
	// GL_AttachShader_Func glAttachShader;
	// GL_BindVertexArray_Func glBindVertexArray;
	// GL_BindAttribLocation_Func glBindAttribLocation;
	// GL_BindBuffer_Func glBindBuffer;
	// GL_BufferData_Func glBufferData;
	// GL_CompileShader_Func glCompileShader;
	// GL_CreateProgram_Func glCreateProgram;
	// GL_CreateShader_Func glCreateShader;
	// GL_DeleteBuffers_Func glDeleteBuffers;
	// GL_DeleteProgram_Func glDeleteProgram;
	// GL_DeleteShader_Func glDeleteShader;
	// GL_DeleteVertexArrays_Func glDeleteVertexArrays;
	// GL_EnableVertexAttribArray_Func glEnableVertexAttribArray;
	// GL_GenBuffers_Func glGenBuffers;
	// GL_GenVertexArrays_Func glGenVertexArrays;
	// GL_GetProgramiv_Func glGetProgramiv;
	// GL_GetProgramInfoLog_Func glGetProgramInfoLog;
	// GL_GetShaderiv_Func glGetShaderiv;
	// GL_GetShaderInfoLog_Func glGetShaderInfoLog;
	// GL_GetUniformLocation_Func glGetUniformLocation;
	// GL_LinkProgram_Func glLinkProgram;
	// GL_ShaderSource_Func glShaderSource;
	// GL_Uniform1i_Func glUniform1i;
	// GL_Uniform4f_Func glUniform4f;
	// GL_UniformMatrix4fv_Func glUniformMatrix4fv;
	// GL_UseProgram_Func glUseProgram;
	// GL_VertexAttribPointer_Func glVertexAttribPointer;

    // bool hasVAOs { false };
    // bool hasCVAs { false };
    // bool hasShaders { false };
    // bool hasVBOs { false };
    // bool hasFBOs { false };
    bool hasLegacy { false };
    bool hasCommon { false };
};

extern GlFunctions gl;
