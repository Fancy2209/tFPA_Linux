#include <SDL3/SDL_init.h>
#include <SDL3/SDL_thread.h>
#include <SDL3/SDL_video.h>
#include <cstdio>
#include <cstdlib>
#include <functional>

#define DO_LOG_OPENGL 0
#if DO_LOG_OPENGL
#define LOG_OPENGL(...) LOG_OPENGL(__VA_ARGS__)
#else
#define LOG_OPENGL(...)
#endif

extern "C" {
#include "glad/gles1.h"
void glActiveTexture_soloader(GLenum texture)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glActiveTexture(texture); 
}
void glAlphaFunc_soloader(GLenum func, GLfloat ref)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glAlphaFunc(func, ref); 
}
void glAlphaFuncx_soloader(GLenum func, GLfixed ref)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glAlphaFuncx(func, ref); 
}
void glBindBuffer_soloader(GLenum target, GLuint buffer)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glBindBuffer(target, buffer); 
}
void glBindTexture_soloader(GLenum target, GLuint texture)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glBindTexture(target, texture); 
}
void glBlendFunc_soloader(GLenum sfactor, GLenum dfactor)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glBlendFunc(sfactor, dfactor); 
}
void glBufferData_soloader(GLenum target, GLsizeiptr size, const void * data, GLenum usage)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glBufferData(target, size, data, usage); 
}
void glBufferSubData_soloader(GLenum target, GLintptr offset, GLsizeiptr size, const void * data)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glBufferSubData(target, offset, size, data); 
}
void glClear_soloader(GLbitfield mask)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glClear(mask); 
}
void glClearColor_soloader(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glClearColor(red, green, blue, alpha); 
}
void glClearColorx_soloader(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glClearColorx(red, green, blue, alpha); 
}
void glClearDepthf_soloader(GLfloat d)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glClearDepthf(d); 
}
void glClearDepthx_soloader(GLfixed depth)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glClearDepthx(depth); 
}
void glClearStencil_soloader(GLint s)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glClearStencil(s); 
}
void glClientActiveTexture_soloader(GLenum texture)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glClientActiveTexture(texture); 
}
void glClipPlanef_soloader(GLenum p, const GLfloat * eqn)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glClipPlanef(p, eqn); 
}
void glClipPlanex_soloader(GLenum plane, const GLfixed * equation)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glClipPlanex(plane, equation); 
}
void glColor4f_soloader(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glColor4f(red, green, blue, alpha); 
}
void glColor4ub_soloader(GLubyte red, GLubyte green, GLubyte blue, GLubyte alpha)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glColor4ub(red, green, blue, alpha); 
}
void glColor4x_soloader(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glColor4x(red, green, blue, alpha); 
}
void glColorMask_soloader(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glColorMask(red, green, blue, alpha); 
}
void glColorPointer_soloader(GLint size, GLenum type, GLsizei stride, const void * pointer)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glColorPointer(size, type, stride, pointer); 
}
void glCompressedTexImage2D_soloader(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const void * data)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glCompressedTexImage2D(target, level, internalformat, width, height, border, imageSize, data); 
}
void glCompressedTexSubImage2D_soloader(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const void * data)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glCompressedTexSubImage2D(target, level, xoffset, yoffset, width, height, format, imageSize, data); 
}
void glCopyTexImage2D_soloader(GLenum target, GLint level, GLenum internalformat, GLint x, GLint y, GLsizei width, GLsizei height, GLint border)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glCopyTexImage2D(target, level, internalformat, x, y, width, height, border); 
}
void glCopyTexSubImage2D_soloader(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint x, GLint y, GLsizei width, GLsizei height)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glCopyTexSubImage2D(target, level, xoffset, yoffset, x, y, width, height); 
}
void glCullFace_soloader(GLenum mode)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glCullFace(mode); 
}
void glDeleteBuffers_soloader(GLsizei n, const GLuint * buffers)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glDeleteBuffers(n, buffers); 
}
void glDeleteTextures_soloader(GLsizei n, const GLuint * textures)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glDeleteTextures(n, textures); 
}
void glDepthFunc_soloader(GLenum func)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glDepthFunc(func); 
}
void glDepthMask_soloader(GLboolean flag)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glDepthMask(flag); 
}
void glDepthRangef_soloader(GLfloat n, GLfloat f)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glDepthRangef(n, f); 
}
void glDepthRangex_soloader(GLfixed n, GLfixed f)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glDepthRangex(n, f); 
}
void glDisable_soloader(GLenum cap)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glDisable(cap); 
}
void glDisableClientState_soloader(GLenum array)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glDisableClientState(array); 
}
void glDrawArrays_soloader(GLenum mode, GLint first, GLsizei count)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glDrawArrays(mode, first, count); 
}
void glDrawElements_soloader(GLenum mode, GLsizei count, GLenum type, const void * indices)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glDrawElements(mode, count, type, indices); 
}
void glEnable_soloader(GLenum cap)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glEnable(cap); 
}
void glEnableClientState_soloader(GLenum array)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glEnableClientState(array); 
}
void glFinish_soloader(void)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glFinish(); 
}
void glFlush_soloader(void)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glFlush(); 
}
void glFogf_soloader(GLenum pname, GLfloat param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glFogf(pname, param); 
}
void glFogfv_soloader(GLenum pname, const GLfloat * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glFogfv(pname, params); 
}
void glFogx_soloader(GLenum pname, GLfixed param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glFogx(pname, param); 
}
void glFogxv_soloader(GLenum pname, const GLfixed * param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glFogxv(pname, param); 
}
void glFrontFace_soloader(GLenum mode)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glFrontFace(mode); 
}
void glFrustumf_soloader(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glFrustumf(l, r, b, t, n, f); 
}
void glFrustumx_soloader(GLfixed l, GLfixed r, GLfixed b, GLfixed t, GLfixed n, GLfixed f)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glFrustumx(l, r, b, t, n, f); 
}
void glGenBuffers_soloader(GLsizei n, GLuint * buffers)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGenBuffers(n, buffers); 
}
void glGenTextures_soloader(GLsizei n, GLuint * textures)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGenTextures(n, textures); 
}
void glGetBooleanv_soloader(GLenum pname, GLboolean * data)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGetBooleanv(pname, data); 
}
void glGetBufferParameteriv_soloader(GLenum target, GLenum pname, GLint * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGetBufferParameteriv(target, pname, params); 
}
void glGetClipPlanef_soloader(GLenum plane, GLfloat * equation)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGetClipPlanef(plane, equation); 
}
void glGetClipPlanex_soloader(GLenum plane, GLfixed * equation)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGetClipPlanex(plane, equation); 
}
GLenum glGetError_soloader(void)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return GL_NO_ERROR;
    GLenum error = glGetError();
    if(error != GL_NO_ERROR) printf("GL ERROR: 0x%X\n", error);
    return GL_NO_ERROR; 
}
void glGetFixedv_soloader(GLenum pname, GLfixed * data)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGetFixedv(pname, data); 
}
void glGetFloatv_soloader(GLenum pname, GLfloat * data)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGetFloatv(pname, data); 
}
void glGetIntegerv_soloader(GLenum pname, GLint * data)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGetIntegerv(pname, data); 
}
void glGetLightfv_soloader(GLenum light, GLenum pname, GLfloat * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGetLightfv(light, pname, params); 
}
void glGetLightxv_soloader(GLenum light, GLenum pname, GLfixed * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGetLightxv(light, pname, params); 
}
void glGetMaterialfv_soloader(GLenum face, GLenum pname, GLfloat * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGetMaterialfv(face, pname, params); 
}
void glGetMaterialxv_soloader(GLenum face, GLenum pname, GLfixed * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGetMaterialxv(face, pname, params); 
}
void glGetPointerv_soloader(GLenum pname, void ** params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGetPointerv(pname, params); 
}
const unsigned char* glGetString_soloader(GLenum name)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return (unsigned char*)"";
    return glGetString(name); 
}
GLboolean glIsBuffer_soloader(GLuint buffer)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return false;
    return glIsBuffer(buffer); 
}
GLboolean glIsEnabled_soloader(GLenum cap)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return false;
    return glIsEnabled(cap); 
}
GLboolean glIsTexture_soloader(GLuint texture)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return false;
    return glIsTexture(texture); 
}
void glGetTexEnvfv_soloader(GLenum target, GLenum pname, GLfloat * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGetTexEnvfv(target, pname, params); 
}
void glGetTexEnviv_soloader(GLenum target, GLenum pname, GLint * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGetTexEnviv(target, pname, params); 
}
void glGetTexEnvxv_soloader(GLenum target, GLenum pname, GLfixed * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGetTexEnvxv(target, pname, params); 
}
void glGetTexParameterfv_soloader(GLenum target, GLenum pname, GLfloat * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGetTexParameterfv(target, pname, params); 
}
void glGetTexParameteriv_soloader(GLenum target, GLenum pname, GLint * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGetTexParameteriv(target, pname, params); 
}
void glGetTexParameterxv_soloader(GLenum target, GLenum pname, GLfixed * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glGetTexParameterxv(target, pname, params); 
}
void glHint_soloader(GLenum target, GLenum mode)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glHint(target, mode); 
}
void glLightModelf_soloader(GLenum pname, GLfloat param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glLightModelf(pname, param); 
}
void glLightModelfv_soloader(GLenum pname, const GLfloat * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glLightModelfv(pname, params); 
}
void glLightModelx_soloader(GLenum pname, GLfixed param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glLightModelx(pname, param); 
}
void glLightModelxv_soloader(GLenum pname, const GLfixed * param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glLightModelxv(pname, param); 
}
void glLightf_soloader(GLenum light, GLenum pname, GLfloat param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glLightf(light, pname, param); 
}
void glLightfv_soloader(GLenum light, GLenum pname, const GLfloat * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glLightfv(light, pname, params); 
}
void glLightx_soloader(GLenum light, GLenum pname, GLfixed param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glLightx(light, pname, param); 
}
void glLightxv_soloader(GLenum light, GLenum pname, const GLfixed * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glLightxv(light, pname, params); 
}
void glLineWidth_soloader(GLfloat width)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glLineWidth(width); 
}
void glLineWidthx_soloader(GLfixed width)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glLineWidthx(width); 
}
void glLoadIdentity_soloader(void)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glLoadIdentity(); 
}
void glLoadMatrixf_soloader(const GLfloat * m)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glLoadMatrixf(m); 
}
void glLoadMatrixx_soloader(const GLfixed * m)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glLoadMatrixx(m); 
}
void glLogicOp_soloader(GLenum opcode)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glLogicOp(opcode); 
}
void glMaterialf_soloader(GLenum face, GLenum pname, GLfloat param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glMaterialf(face, pname, param); 
}
void glMaterialfv_soloader(GLenum face, GLenum pname, const GLfloat * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glMaterialfv(face, pname, params); 
}
void glMaterialx_soloader(GLenum face, GLenum pname, GLfixed param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glMaterialx(face, pname, param); 
}
void glMaterialxv_soloader(GLenum face, GLenum pname, const GLfixed * param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glMaterialxv(face, pname, param); 
}
void glMatrixMode_soloader(GLenum mode)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glMatrixMode(mode); 
}
void glMultMatrixf_soloader(const GLfloat * m)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glMultMatrixf(m); 
}
void glMultMatrixx_soloader(const GLfixed * m)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glMultMatrixx(m); 
}
void glMultiTexCoord4f_soloader(GLenum target, GLfloat s, GLfloat t, GLfloat r, GLfloat q)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glMultiTexCoord4f(target, s, t, r, q); 
}
void glMultiTexCoord4x_soloader(GLenum texture, GLfixed s, GLfixed t, GLfixed r, GLfixed q)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glMultiTexCoord4x(texture, s, t, r, q); 
}
void glNormal3f_soloader(GLfloat nx, GLfloat ny, GLfloat nz)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glNormal3f(nx, ny, nz); 
}
void glNormal3x_soloader(GLfixed nx, GLfixed ny, GLfixed nz)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glNormal3x(nx, ny, nz); 
}
void glNormalPointer_soloader(GLenum type, GLsizei stride, const void * pointer)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glNormalPointer(type, stride, pointer); 
}
void glOrthof_soloader(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glOrthof(l, r, b, t, n, f); 
}
void glOrthox_soloader(GLfixed l, GLfixed r, GLfixed b, GLfixed t, GLfixed n, GLfixed f)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glOrthox(l, r, b, t, n, f); 
}
void glPixelStorei_soloader(GLenum pname, GLint param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glPixelStorei(pname, param); 
}
void glPointParameterf_soloader(GLenum pname, GLfloat param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glPointParameterf(pname, param); 
}
void glPointParameterfv_soloader(GLenum pname, const GLfloat * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glPointParameterfv(pname, params); 
}
void glPointParameterx_soloader(GLenum pname, GLfixed param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glPointParameterx(pname, param); 
}
void glPointParameterxv_soloader(GLenum pname, const GLfixed * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glPointParameterxv(pname, params); 
}
void glPointSize_soloader(GLfloat size)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glPointSize(size); 
}
void glPointSizex_soloader(GLfixed size)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glPointSizex(size); 
}
void glPolygonOffset_soloader(GLfloat factor, GLfloat units)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glPolygonOffset(factor, units); 
}
void glPolygonOffsetx_soloader(GLfixed factor, GLfixed units)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glPolygonOffsetx(factor, units); 
}
void glPopMatrix_soloader(void)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glPopMatrix(); 
}
void glPushMatrix_soloader(void)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glPushMatrix(); 
}
void glReadPixels_soloader(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void * pixels)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glReadPixels(x, y, width, height, format, type, pixels); 
}
void glRotatef_soloader(GLfloat angle, GLfloat x, GLfloat y, GLfloat z)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glRotatef(angle, x, y, z); 
}
void glRotatex_soloader(GLfixed angle, GLfixed x, GLfixed y, GLfixed z)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glRotatex(angle, x, y, z); 
}
void glSampleCoverage_soloader(GLfloat value, GLboolean invert)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glSampleCoverage(value, invert); 
}
void glSampleCoveragex_soloader(GLclampx value, GLboolean invert)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glSampleCoveragex(value, invert); 
}
void glScalef_soloader(GLfloat x, GLfloat y, GLfloat z)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glScalef(x, y, z); 
}
void glScalex_soloader(GLfixed x, GLfixed y, GLfixed z)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glScalex(x, y, z); 
}
void glScissor_soloader(GLint x, GLint y, GLsizei width, GLsizei height)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glScissor(x, y, width, height); 
}
void glShadeModel_soloader(GLenum mode)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glShadeModel(mode); 
}
void glStencilFunc_soloader(GLenum func, GLint ref, GLuint mask)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glStencilFunc(func, ref, mask); 
}
void glStencilMask_soloader(GLuint mask)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glStencilMask(mask); 
}
void glStencilOp_soloader(GLenum fail, GLenum zfail, GLenum zpass)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glStencilOp(fail, zfail, zpass); 
}
void glTexCoordPointer_soloader(GLint size, GLenum type, GLsizei stride, const void * pointer)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glTexCoordPointer(size, type, stride, pointer); 
}
void glTexEnvf_soloader(GLenum target, GLenum pname, GLfloat param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glTexEnvf(target, pname, param); 
}
void glTexEnvfv_soloader(GLenum target, GLenum pname, const GLfloat * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glTexEnvfv(target, pname, params); 
}
void glTexEnvi_soloader(GLenum target, GLenum pname, GLint param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glTexEnvi(target, pname, param); 
}
void glTexEnviv_soloader(GLenum target, GLenum pname, const GLint * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glTexEnviv(target, pname, params); 
}
void glTexEnvx_soloader(GLenum target, GLenum pname, GLfixed param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glTexEnvx(target, pname, param); 
}
void glTexEnvxv_soloader(GLenum target, GLenum pname, const GLfixed * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glTexEnvxv(target, pname, params); 
}
void glTexImage2D_soloader(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void * pixels)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glTexImage2D(target, level, internalformat, width, height, border, format, type, pixels); 
}
void glTexParameterf_soloader(GLenum target, GLenum pname, GLfloat param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glTexParameterf(target, pname, param); 
}
void glTexParameterfv_soloader(GLenum target, GLenum pname, const GLfloat * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glTexParameterfv(target, pname, params); 
}
void glTexParameteri_soloader(GLenum target, GLenum pname, GLint param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glTexParameteri(target, pname, param); 
}
void glTexParameteriv_soloader(GLenum target, GLenum pname, const GLint * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glTexParameteriv(target, pname, params); 
}
void glTexParameterx_soloader(GLenum target, GLenum pname, GLfixed param)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glTexParameterx(target, pname, param); 
}
void glTexParameterxv_soloader(GLenum target, GLenum pname, const GLfixed * params)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glTexParameterxv(target, pname, params); 
}
void glTexSubImage2D_soloader(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void * pixels)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glTexSubImage2D(target, level, xoffset, yoffset, width, height, format, type, pixels); 
}
void glTranslatef_soloader(GLfloat x, GLfloat y, GLfloat z)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glTranslatef(x, y, z); 
}
void glTranslatex_soloader(GLfixed x, GLfixed y, GLfixed z)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glTranslatex(x, y, z); 
}
void glVertexPointer_soloader(GLint size, GLenum type, GLsizei stride, const void * pointer)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glVertexPointer(size, type, stride, pointer); 
}
void glViewport_soloader(GLint x, GLint y, GLsizei width, GLsizei height)  { 
    LOG_OPENGL("GL FUNCTION %s IN THREAD 0x%lX WITH CONTEXT %p\n", __PRETTY_FUNCTION__, SDL_GetCurrentThreadID(), SDL_GL_GetCurrentContext());
    if(!SDL_GL_GetCurrentContext()) return;
    glViewport(x, y, width, height);
}
}