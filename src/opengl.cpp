extern "C" {
#include "glad/gles1.h"
void glActiveTexture_soloader(GLenum texture)  { 
    glActiveTexture(texture); 
}
void glAlphaFunc_soloader(GLenum func, GLfloat ref)  { 
    glAlphaFunc(func, ref); 
}
void glAlphaFuncx_soloader(GLenum func, GLfixed ref)  { 
    glAlphaFuncx(func, ref); 
}
void glBindBuffer_soloader(GLenum target, GLuint buffer)  { 
    glBindBuffer(target, buffer); 
}
void glBindTexture_soloader(GLenum target, GLuint texture)  { 
    glBindTexture(target, texture); 
}
void glBlendFunc_soloader(GLenum sfactor, GLenum dfactor)  { 
    glBlendFunc(sfactor, dfactor); 
}
void glBufferData_soloader(GLenum target, GLsizeiptr size, const void * data, GLenum usage)  { 
    glBufferData(target, size, data, usage); 
}
void glBufferSubData_soloader(GLenum target, GLintptr offset, GLsizeiptr size, const void * data)  { 
    glBufferSubData(target, offset, size, data); 
}
void glClear_soloader(GLbitfield mask)  { 
    glClear(mask); 
}
void glClearColor_soloader(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)  { 
    glClearColor(red, green, blue, alpha); 
}
void glClearColorx_soloader(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha)  { 
    glClearColorx(red, green, blue, alpha); 
}
void glClearDepthf_soloader(GLfloat d)  { 
    glClearDepthf(d); 
}
void glClearDepthx_soloader(GLfixed depth)  { 
    glClearDepthx(depth); 
}
void glClearStencil_soloader(GLint s)  { 
    glClearStencil(s); 
}
void glClientActiveTexture_soloader(GLenum texture)  { 
    glClientActiveTexture(texture); 
}
void glClipPlanef_soloader(GLenum p, const GLfloat * eqn)  { 
    glClipPlanef(p, eqn); 
}
void glClipPlanex_soloader(GLenum plane, const GLfixed * equation)  { 
    glClipPlanex(plane, equation); 
}
void glColor4f_soloader(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)  { 
    glColor4f(red, green, blue, alpha); 
}
void glColor4ub_soloader(GLubyte red, GLubyte green, GLubyte blue, GLubyte alpha)  { 
    glColor4ub(red, green, blue, alpha); 
}
void glColor4x_soloader(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha)  { 
    glColor4x(red, green, blue, alpha); 
}
void glColorMask_soloader(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha)  { 
    glColorMask(red, green, blue, alpha); 
}
void glColorPointer_soloader(GLint size, GLenum type, GLsizei stride, const void * pointer)  { 
    glColorPointer(size, type, stride, pointer); 
}
void glCompressedTexImage2D_soloader(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const void * data)  { 
    glCompressedTexImage2D(target, level, internalformat, width, height, border, imageSize, data); 
}
void glCompressedTexSubImage2D_soloader(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const void * data)  { 
    glCompressedTexSubImage2D(target, level, xoffset, yoffset, width, height, format, imageSize, data); 
}
void glCopyTexImage2D_soloader(GLenum target, GLint level, GLenum internalformat, GLint x, GLint y, GLsizei width, GLsizei height, GLint border)  { 
    glCopyTexImage2D(target, level, internalformat, x, y, width, height, border); 
}
void glCopyTexSubImage2D_soloader(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint x, GLint y, GLsizei width, GLsizei height)  { 
    glCopyTexSubImage2D(target, level, xoffset, yoffset, x, y, width, height); 
}
void glCullFace_soloader(GLenum mode)  { 
    glCullFace(mode); 
}
void glDeleteBuffers_soloader(GLsizei n, const GLuint * buffers)  { 
    glDeleteBuffers(n, buffers); 
}
void glDeleteTextures_soloader(GLsizei n, const GLuint * textures)  { 
    glDeleteTextures(n, textures); 
}
void glDepthFunc_soloader(GLenum func)  { 
    glDepthFunc(func); 
}
void glDepthMask_soloader(GLboolean flag)  { 
    glDepthMask(flag); 
}
void glDepthRangef_soloader(GLfloat n, GLfloat f)  { 
    glDepthRangef(n, f); 
}
void glDepthRangex_soloader(GLfixed n, GLfixed f)  { 
    glDepthRangex(n, f); 
}
void glDisable_soloader(GLenum cap)  { 
    glDisable(cap); 
}
void glDisableClientState_soloader(GLenum array)  { 
    glDisableClientState(array); 
}
void glDrawArrays_soloader(GLenum mode, GLint first, GLsizei count)  { 
    glDrawArrays(mode, first, count); 
}
void glDrawElements_soloader(GLenum mode, GLsizei count, GLenum type, const void * indices)  { 
    glDrawElements(mode, count, type, indices); 
}
void glEnable_soloader(GLenum cap)  { 
    glEnable(cap); 
}
void glEnableClientState_soloader(GLenum array)  { 
    glEnableClientState(array); 
}
void glFinish_soloader(void)  { 
    glFinish(); 
}
void glFlush_soloader(void)  { 
    glFlush(); 
}
void glFogf_soloader(GLenum pname, GLfloat param)  { 
    glFogf(pname, param); 
}
void glFogfv_soloader(GLenum pname, const GLfloat * params)  { 
    glFogfv(pname, params); 
}
void glFogx_soloader(GLenum pname, GLfixed param)  { 
    glFogx(pname, param); 
}
void glFogxv_soloader(GLenum pname, const GLfixed * param)  { 
    glFogxv(pname, param); 
}
void glFrontFace_soloader(GLenum mode)  { 
    glFrontFace(mode); 
}
void glFrustumf_soloader(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f)  { 
    glFrustumf(l, r, b, t, n, f); 
}
void glFrustumx_soloader(GLfixed l, GLfixed r, GLfixed b, GLfixed t, GLfixed n, GLfixed f)  { 
    glFrustumx(l, r, b, t, n, f); 
}
void glGenBuffers_soloader(GLsizei n, GLuint * buffers)  { 
    glGenBuffers(n, buffers); 
}
void glGenTextures_soloader(GLsizei n, GLuint * textures)  { 
    glGenTextures(n, textures); 
}
void glGetBooleanv_soloader(GLenum pname, GLboolean * data)  { 
    glGetBooleanv(pname, data); 
}
void glGetBufferParameteriv_soloader(GLenum target, GLenum pname, GLint * params)  { 
    glGetBufferParameteriv(target, pname, params); 
}
void glGetClipPlanef_soloader(GLenum plane, GLfloat * equation)  { 
    glGetClipPlanef(plane, equation); 
}
void glGetClipPlanex_soloader(GLenum plane, GLfixed * equation)  { 
    glGetClipPlanex(plane, equation); 
}
GLenum glGetError_soloader(void)  { 
    return GL_NO_ERROR; 
}
void glGetFixedv_soloader(GLenum pname, GLfixed * data)  { 
    glGetFixedv(pname, data); 
}
void glGetFloatv_soloader(GLenum pname, GLfloat * data)  { 
    glGetFloatv(pname, data); 
}
void glGetIntegerv_soloader(GLenum pname, GLint * data)  { 
    glGetIntegerv(pname, data); 
}
void glGetLightfv_soloader(GLenum light, GLenum pname, GLfloat * params)  { 
    glGetLightfv(light, pname, params); 
}
void glGetLightxv_soloader(GLenum light, GLenum pname, GLfixed * params)  { 
    glGetLightxv(light, pname, params); 
}
void glGetMaterialfv_soloader(GLenum face, GLenum pname, GLfloat * params)  { 
    glGetMaterialfv(face, pname, params); 
}
void glGetMaterialxv_soloader(GLenum face, GLenum pname, GLfixed * params)  { 
    glGetMaterialxv(face, pname, params); 
}
void glGetPointerv_soloader(GLenum pname, void ** params)  { 
    glGetPointerv(pname, params); 
}
const unsigned char* glGetString_soloader(GLenum name)  { 
    return glGetString(name); 
}
GLboolean glIsBuffer_soloader(GLuint buffer)  { 
    return glIsBuffer(buffer); 
}
GLboolean glIsEnabled_soloader(GLenum cap)  { 
    return glIsEnabled(cap); 
}
GLboolean glIsTexture_soloader(GLuint texture)  { 
    return glIsTexture(texture); 
}
void glGetTexEnvfv_soloader(GLenum target, GLenum pname, GLfloat * params)  { 
    glGetTexEnvfv(target, pname, params); 
}
void glGetTexEnviv_soloader(GLenum target, GLenum pname, GLint * params)  { 
    glGetTexEnviv(target, pname, params); 
}
void glGetTexEnvxv_soloader(GLenum target, GLenum pname, GLfixed * params)  { 
    glGetTexEnvxv(target, pname, params); 
}
void glGetTexParameterfv_soloader(GLenum target, GLenum pname, GLfloat * params)  { 
    glGetTexParameterfv(target, pname, params); 
}
void glGetTexParameteriv_soloader(GLenum target, GLenum pname, GLint * params)  { 
    glGetTexParameteriv(target, pname, params); 
}
void glGetTexParameterxv_soloader(GLenum target, GLenum pname, GLfixed * params)  { 
    glGetTexParameterxv(target, pname, params); 
}
void glHint_soloader(GLenum target, GLenum mode)  { 
    glHint(target, mode); 
}
void glLightModelf_soloader(GLenum pname, GLfloat param)  { 
    glLightModelf(pname, param); 
}
void glLightModelfv_soloader(GLenum pname, const GLfloat * params)  { 
    glLightModelfv(pname, params); 
}
void glLightModelx_soloader(GLenum pname, GLfixed param)  { 
    glLightModelx(pname, param); 
}
void glLightModelxv_soloader(GLenum pname, const GLfixed * param)  { 
    glLightModelxv(pname, param); 
}
void glLightf_soloader(GLenum light, GLenum pname, GLfloat param)  { 
    glLightf(light, pname, param); 
}
void glLightfv_soloader(GLenum light, GLenum pname, const GLfloat * params)  { 
    glLightfv(light, pname, params); 
}
void glLightx_soloader(GLenum light, GLenum pname, GLfixed param)  { 
    glLightx(light, pname, param); 
}
void glLightxv_soloader(GLenum light, GLenum pname, const GLfixed * params)  { 
    glLightxv(light, pname, params); 
}
void glLineWidth_soloader(GLfloat width)  { 
    glLineWidth(width); 
}
void glLineWidthx_soloader(GLfixed width)  { 
    glLineWidthx(width); 
}
void glLoadIdentity_soloader(void)  { 
    glLoadIdentity(); 
}
void glLoadMatrixf_soloader(const GLfloat * m)  { 
    glLoadMatrixf(m); 
}
void glLoadMatrixx_soloader(const GLfixed * m)  { 
    glLoadMatrixx(m); 
}
void glLogicOp_soloader(GLenum opcode)  { 
    glLogicOp(opcode); 
}
void glMaterialf_soloader(GLenum face, GLenum pname, GLfloat param)  { 
    glMaterialf(face, pname, param); 
}
void glMaterialfv_soloader(GLenum face, GLenum pname, const GLfloat * params)  { 
    glMaterialfv(face, pname, params); 
}
void glMaterialx_soloader(GLenum face, GLenum pname, GLfixed param)  { 
    glMaterialx(face, pname, param); 
}
void glMaterialxv_soloader(GLenum face, GLenum pname, const GLfixed * param)  { 
    glMaterialxv(face, pname, param); 
}
void glMatrixMode_soloader(GLenum mode)  { 
    glMatrixMode(mode); 
}
void glMultMatrixf_soloader(const GLfloat * m)  { 
    glMultMatrixf(m); 
}
void glMultMatrixx_soloader(const GLfixed * m)  { 
    glMultMatrixx(m); 
}
void glMultiTexCoord4f_soloader(GLenum target, GLfloat s, GLfloat t, GLfloat r, GLfloat q)  { 
    glMultiTexCoord4f(target, s, t, r, q); 
}
void glMultiTexCoord4x_soloader(GLenum texture, GLfixed s, GLfixed t, GLfixed r, GLfixed q)  { 
    glMultiTexCoord4x(texture, s, t, r, q); 
}
void glNormal3f_soloader(GLfloat nx, GLfloat ny, GLfloat nz)  { 
    glNormal3f(nx, ny, nz); 
}
void glNormal3x_soloader(GLfixed nx, GLfixed ny, GLfixed nz)  { 
    glNormal3x(nx, ny, nz); 
}
void glNormalPointer_soloader(GLenum type, GLsizei stride, const void * pointer)  { 
    glNormalPointer(type, stride, pointer); 
}
void glOrthof_soloader(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f)  { 
    glOrthof(l, r, b, t, n, f); 
}
void glOrthox_soloader(GLfixed l, GLfixed r, GLfixed b, GLfixed t, GLfixed n, GLfixed f)  { 
    glOrthox(l, r, b, t, n, f); 
}
void glPixelStorei_soloader(GLenum pname, GLint param)  { 
    glPixelStorei(pname, param); 
}
void glPointParameterf_soloader(GLenum pname, GLfloat param)  { 
    glPointParameterf(pname, param); 
}
void glPointParameterfv_soloader(GLenum pname, const GLfloat * params)  { 
    glPointParameterfv(pname, params); 
}
void glPointParameterx_soloader(GLenum pname, GLfixed param)  { 
    glPointParameterx(pname, param); 
}
void glPointParameterxv_soloader(GLenum pname, const GLfixed * params)  { 
    glPointParameterxv(pname, params); 
}
void glPointSize_soloader(GLfloat size)  { 
    glPointSize(size); 
}
void glPointSizex_soloader(GLfixed size)  { 
    glPointSizex(size); 
}
void glPolygonOffset_soloader(GLfloat factor, GLfloat units)  { 
    glPolygonOffset(factor, units); 
}
void glPolygonOffsetx_soloader(GLfixed factor, GLfixed units)  { 
    glPolygonOffsetx(factor, units); 
}
void glPopMatrix_soloader(void)  { 
    glPopMatrix(); 
}
void glPushMatrix_soloader(void)  { 
    glPushMatrix(); 
}
void glReadPixels_soloader(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void * pixels)  { 
    glReadPixels(x, y, width, height, format, type, pixels); 
}
void glRotatef_soloader(GLfloat angle, GLfloat x, GLfloat y, GLfloat z)  { 
    glRotatef(angle, x, y, z); 
}
void glRotatex_soloader(GLfixed angle, GLfixed x, GLfixed y, GLfixed z)  { 
    glRotatex(angle, x, y, z); 
}
void glSampleCoverage_soloader(GLfloat value, GLboolean invert)  { 
    glSampleCoverage(value, invert); 
}
void glSampleCoveragex_soloader(GLclampx value, GLboolean invert)  { 
    glSampleCoveragex(value, invert); 
}
void glScalef_soloader(GLfloat x, GLfloat y, GLfloat z)  { 
    glScalef(x, y, z); 
}
void glScalex_soloader(GLfixed x, GLfixed y, GLfixed z)  { 
    glScalex(x, y, z); 
}
void glScissor_soloader(GLint x, GLint y, GLsizei width, GLsizei height)  { 
    glScissor(x, y, width, height); 
}
void glShadeModel_soloader(GLenum mode)  { 
    glShadeModel(mode); 
}
void glStencilFunc_soloader(GLenum func, GLint ref, GLuint mask)  { 
    glStencilFunc(func, ref, mask); 
}
void glStencilMask_soloader(GLuint mask)  { 
    glStencilMask(mask); 
}
void glStencilOp_soloader(GLenum fail, GLenum zfail, GLenum zpass)  { 
    glStencilOp(fail, zfail, zpass); 
}
void glTexCoordPointer_soloader(GLint size, GLenum type, GLsizei stride, const void * pointer)  { 
    glTexCoordPointer(size, type, stride, pointer); 
}
void glTexEnvf_soloader(GLenum target, GLenum pname, GLfloat param)  { 
    glTexEnvf(target, pname, param); 
}
void glTexEnvfv_soloader(GLenum target, GLenum pname, const GLfloat * params)  { 
    glTexEnvfv(target, pname, params); 
}
void glTexEnvi_soloader(GLenum target, GLenum pname, GLint param)  { 
    glTexEnvi(target, pname, param); 
}
void glTexEnviv_soloader(GLenum target, GLenum pname, const GLint * params)  { 
    glTexEnviv(target, pname, params); 
}
void glTexEnvx_soloader(GLenum target, GLenum pname, GLfixed param)  { 
    glTexEnvx(target, pname, param); 
}
void glTexEnvxv_soloader(GLenum target, GLenum pname, const GLfixed * params)  { 
    glTexEnvxv(target, pname, params); 
}
void glTexImage2D_soloader(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void * pixels)  { 
    glTexImage2D(target, level, internalformat, width, height, border, format, type, pixels); 
}
void glTexParameterf_soloader(GLenum target, GLenum pname, GLfloat param)  { 
    glTexParameterf(target, pname, param); 
}
void glTexParameterfv_soloader(GLenum target, GLenum pname, const GLfloat * params)  { 
    glTexParameterfv(target, pname, params); 
}
void glTexParameteri_soloader(GLenum target, GLenum pname, GLint param)  { 
    glTexParameteri(target, pname, param); 
}
void glTexParameteriv_soloader(GLenum target, GLenum pname, const GLint * params)  { 
    glTexParameteriv(target, pname, params); 
}
void glTexParameterx_soloader(GLenum target, GLenum pname, GLfixed param)  { 
    glTexParameterx(target, pname, param); 
}
void glTexParameterxv_soloader(GLenum target, GLenum pname, const GLfixed * params)  { 
    glTexParameterxv(target, pname, params); 
}
void glTexSubImage2D_soloader(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void * pixels)  { 
    glTexSubImage2D(target, level, xoffset, yoffset, width, height, format, type, pixels); 
}
void glTranslatef_soloader(GLfloat x, GLfloat y, GLfloat z)  { 
    glTranslatef(x, y, z); 
}
void glTranslatex_soloader(GLfixed x, GLfixed y, GLfixed z)  { 
    glTranslatex(x, y, z); 
}
void glVertexPointer_soloader(GLint size, GLenum type, GLsizei stride, const void * pointer)  { 
    glVertexPointer(size, type, stride, pointer); 
}
void glViewport_soloader(GLint x, GLint y, GLsizei width, GLsizei height)  { 
    glViewport(x, y, width, height);
}
}