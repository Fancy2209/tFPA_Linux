/* imports.c -- .so import resolution
 *
 * Copyright (C) 2021 fgsfds, Andy Nguyen (original code for Switch)
 * Copyright (C) 2025 Jaakko Lukkari
 *
 * This software may be modified and distributed under the terms
 * of the MIT license.  See the LICENSE file for details.
 */

#include <SDL3/SDL_egl.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>
#include <assert.h>
#include <math.h>
#include <dirent.h>
#include <locale.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <malloc.h>
#define _GNU_SOURCE
#include <math.h>
#include <pthread.h>
#include <semaphore.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>
#include <wchar.h>
#include <wctype.h>

#include "config.h"
#include "so_util.h"
#include "util.h"

#include <AFakeNative/AFakeNative.h>
#include <SLES/OpenSLES.h>
#include <SLES/OpenSLES_Android.h>

extern uintptr_t __cxa_atexit;

extern uintptr_t __stack_chk_fail;

// Use glibc's __ctype_b_loc() instead of newlib's _ctype_
static char *__ctype_ = NULL;

// this is supposed to be an array of FILEs, which have a different size in
// libMaxPayne instead use it to determine whether it's trying to print to
// stdout/stderr
static uint8_t fake_sF[3][0x100]; // stdout, stderr, stdin

static uint64_t __stack_chk_guard_fake = 0x4242424242424242;

FILE *stderr_fake = (FILE *)0x1337;

// Add errno compatibility for glibc
int *__errno_location_fake(void) { return &errno; }

void __assert2(const char *file, int line, const char *func, const char *expr) {
  debugPrintf("assertion failed:\n%s:%d (%s): %s\n", file, line, func, expr);
  assert(0);
}

int __android_log_print(int prio, const char *tag, const char *fmt, ...) {
#ifdef DEBUG_LOG
  va_list list;
  static char string[0x1000];

  va_start(list, fmt);
  vsnprintf(string, sizeof(string), fmt, list);
  va_end(list);

  debugPrintf("%s: %s\n", tag, string);
#endif
  return 0;
}

int fake_fprintf(FILE *stream, const char *fmt, ...) {
  int ret = 0;
#ifdef DEBUG_LOG
  va_list list;
  static char string[0x1000];

  va_start(list, fmt);
  ret = vsnprintf(string, sizeof(string), fmt, list);
  va_end(list);

  debugPrintf("%s", string);
#endif
  return ret;
}

// pthread stuff
// have to wrap it since struct sizes are different


typedef struct {
    pthread_attr_t *real_ptr; // replaces `uint32_t flags;`
    int32_t magic; // replaces `void * stack_base;`
    size_t stack_size;
    size_t guard_size;
    int32_t sched_policy;
    int32_t sched_priority;
} pthread_attr_t_bionic;

typedef struct {
    pthread_mutex_t *real_ptr; // replaces `int volatile value;`
} pthread_mutex_t_bionic;

typedef struct {
    pthread_cond_t *real_ptr; // replaces `int volatile value;`
} pthread_cond_t_bionic;

#define PTHR_MAX_OBJECTS 1024

#define BIONIC_PTHREAD_COND_INITIALIZER              0
#define BIONIC_PTHREAD_MUTEX_INITIALIZER             0
#define BIONIC_PTHREAD_RECURSIVE_MUTEX_INITIALIZER   0x4000
#define BIONIC_PTHREAD_ERRORCHECK_MUTEX_INITIALIZER  0x8000

enum {
    BIONIC_PTHREAD_MUTEX_NORMAL = 0,
    BIONIC_PTHREAD_MUTEX_RECURSIVE = 1,
    BIONIC_PTHREAD_MUTEX_ERRORCHECK = 2,

    BIONIC_PTHREAD_MUTEX_ERRORCHECK_NP = BIONIC_PTHREAD_MUTEX_ERRORCHECK,
    BIONIC_PTHREAD_MUTEX_RECURSIVE_NP  = BIONIC_PTHREAD_MUTEX_RECURSIVE,

    BIONIC_PTHREAD_MUTEX_DEFAULT = BIONIC_PTHREAD_MUTEX_NORMAL
};

#define PTHR_INLINE static inline __attribute__((always_inline))

void * initializedObjects[PTHR_MAX_OBJECTS] = {0};
static pthread_mutex_t pthr_mutex = PTHREAD_MUTEX_INITIALIZER;

#define PTHR_LOCK pthread_mutex_lock(&pthr_mutex);

#define PTHR_UNLOCK pthread_mutex_unlock(&pthr_mutex);

int isObjectInitialized(const void * mut) {
    PTHR_LOCK
    for (int i = 0; i < PTHR_MAX_OBJECTS; ++i) {
        if (initializedObjects[i] == mut) {
            PTHR_UNLOCK
            return 1;
        }
    }
    PTHR_UNLOCK
    return 0;
}

int rememberObject(void * mut) {
    PTHR_LOCK
    for (int i = 0; i < PTHR_MAX_OBJECTS; ++i) {
        if (initializedObjects[i] == 0) {
            initializedObjects[i] = mut;
            PTHR_UNLOCK
            return 1;
        }
    }
    PTHR_UNLOCK
    return 0;
}

int forgetObject(const void * mut) {
    PTHR_LOCK
    for (int i = 0; i < PTHR_MAX_OBJECTS; ++i) {
        if (initializedObjects[i] == mut) {
            initializedObjects[i] = 0;
            PTHR_UNLOCK
            return 1;
        }
    }
    PTHR_UNLOCK
    return 0;
}

// null check for `attr` must be performed before this
PTHR_INLINE int _attr_t_static_init(pthread_attr_t_bionic * attr) {
    if (attr->magic != 0x42424242) {
        attr->magic = 0x42424242;
        attr->real_ptr = malloc(sizeof(pthread_attr_t));
        return pthread_attr_init(attr->real_ptr);
    }
    return 0;
}

// null check for `mutex` param must be performed before this, `attr` is fine as null
PTHR_INLINE int _mutex_t_static_init(pthread_mutex_t_bionic * mutex, const pthread_mutexattr_t * attr) {
    int ret = 0, kind = PTHREAD_MUTEX_NORMAL;

    if (isObjectInitialized(mutex)) {
        //logv_debug("mutex already initialized: %p", mutex);
        return ret;
    }

    if (attr) {
        pthread_mutexattr_gettype((pthread_mutexattr_t *) attr, &kind);
    } else {
        if (* (int *) mutex == BIONIC_PTHREAD_MUTEX_INITIALIZER) kind = PTHREAD_MUTEX_NORMAL;
        else if (* (int *) mutex == BIONIC_PTHREAD_RECURSIVE_MUTEX_INITIALIZER) kind = PTHREAD_MUTEX_RECURSIVE;
        else if (* (int *) mutex == BIONIC_PTHREAD_ERRORCHECK_MUTEX_INITIALIZER) kind = PTHREAD_MUTEX_ERRORCHECK;
    }

    pthread_mutex_t mut;
    mutex->real_ptr = malloc(sizeof(pthread_mutex_t));
    memcpy(mutex->real_ptr, &mut, sizeof(pthread_mutex_t));

    pthread_mutexattr_t mutattr;
    pthread_mutexattr_init(&mutattr);
    pthread_mutexattr_settype(&mutattr, kind);
    ret = pthread_mutex_init(mutex->real_ptr, &mutattr);
    pthread_mutexattr_destroy(&mutattr);

    if (ret == 0) {
        rememberObject(mutex);
    } else {
        fprintf(stderr, "mutex initialization for %p has failed\n", mutex);
    }

    return ret;
}

// null check for `cond` param must be performed before this, `attr` is fine as null
PTHR_INLINE int _cond_t_static_init(pthread_cond_t_bionic * cond, const pthread_condattr_t * attr) {
    int ret = 0;

    if (isObjectInitialized(cond)) {
        //logv_debug("cond already initialized: %p", cond);
        return ret;
    }

    pthread_cond_t c;
    cond->real_ptr = malloc(sizeof(pthread_cond_t));
    memcpy(cond->real_ptr, &c, sizeof(pthread_cond_t));

    ret = pthread_cond_init(cond->real_ptr, attr);

    if (ret == 0) {
        rememberObject(cond);
    } else {
        fprintf(stderr, "cond initialization for %p has failed\n", cond);
    }

    return ret;
}

int pthread_create_soloader(pthread_t *thread, const pthread_attr_t_bionic *attr, void *(*start)(void *), void *param) {
    int ret;

    if (!attr) {
        pthread_attr_t a;
        pthread_attr_init(&a);
        pthread_attr_setstacksize(&a, 512 * 1024);
        ret = pthread_create(thread, &a, start, param);
        pthread_attr_destroy(&a);
    } else{
        _attr_t_static_init((pthread_attr_t_bionic *) attr);
        pthread_attr_setstacksize(attr->real_ptr, 512 * 1024);
        ret = pthread_create(thread, attr->real_ptr, start, param);
    }

    return ret;
}

int pthread_mutexattr_init_soloader(pthread_mutexattr_t *attr)
{
    return pthread_mutexattr_init(attr);
}

int pthread_mutexattr_settype_soloader(pthread_mutexattr_t *attr, int type)
{
    return pthread_mutexattr_settype(attr, type);
}

int pthread_mutexattr_destroy_soloader(pthread_mutexattr_t *attr)
{
    return pthread_mutexattr_destroy(attr);
}
#include <signal.h>
int pthread_kill_soloader(pthread_t thread, int sig)
{
    return pthread_kill(thread, sig);
}

int pthread_mutex_init_soloader(pthread_mutex_t_bionic *uid, const pthread_mutexattr_t *attr)
{
    if (!uid) return EINVAL;
    return _mutex_t_static_init(uid, attr);
}

int pthread_mutex_destroy_soloader(pthread_mutex_t_bionic *mutex)
{
    if (!mutex) return 0;
    forgetObject(mutex);
    int ret = pthread_mutex_destroy(mutex->real_ptr);
    if (mutex->real_ptr) free(mutex->real_ptr);
    mutex->real_ptr = 0x0;
    return ret;
}

int pthread_mutex_lock_soloader(pthread_mutex_t_bionic *mutex)
{
    if (!mutex) return EINVAL;
    _mutex_t_static_init(mutex, NULL);
    return pthread_mutex_lock(mutex->real_ptr);
}

int pthread_mutex_trylock_soloader(pthread_mutex_t_bionic *mutex)
{
    if (!mutex) return EINVAL;
    _mutex_t_static_init(mutex, NULL);
    return pthread_mutex_trylock(mutex->real_ptr);
}

int pthread_mutex_unlock_soloader(pthread_mutex_t_bionic *mutex)
{
    if (!mutex) return EINVAL;
    if (!mutex->real_ptr) return EINVAL;
    return pthread_mutex_unlock(mutex->real_ptr);
}

int pthread_join_soloader(pthread_t thread, void **value_ptr)
{
    return pthread_join(thread, value_ptr);
}

int pthread_condattr_init_soloader(pthread_condattr_t *attr)
{
    if (!attr) return EINVAL;
    return pthread_condattr_init(attr);
}

int pthread_condattr_destroy_soloader(pthread_condattr_t *attr)
{
    if (!attr) return EINVAL;
    return pthread_condattr_destroy(attr);
}

int pthread_cond_init_soloader(pthread_cond_t_bionic *cond,
                               const pthread_condattr_t *attr)
{
    if (!cond) return EINVAL;

    return _cond_t_static_init(cond, attr);
}

int pthread_cond_destroy_soloader(pthread_cond_t_bionic *cond)
{
    if (!cond) return 0;
    forgetObject(cond);
    int ret = pthread_cond_destroy(cond->real_ptr);
    if (cond->real_ptr) free(cond->real_ptr);
    cond->real_ptr = 0x0;
    return ret;
}

int pthread_cond_signal_soloader(pthread_cond_t_bionic *cond)
{
    if (!cond) return EINVAL;

    _cond_t_static_init(cond, NULL);

    return pthread_cond_signal(cond->real_ptr);
}

int pthread_cond_timedwait_soloader(pthread_cond_t_bionic *cond, pthread_mutex_t_bionic *mutex, struct timespec *abstime)
{
    if (!cond || !mutex) return EINVAL;

    _cond_t_static_init(cond, NULL);
    _mutex_t_static_init(mutex, NULL);

    return pthread_cond_timedwait(cond->real_ptr, mutex->real_ptr, abstime);
}


int pthread_cond_wait_soloader(pthread_cond_t_bionic *cond, pthread_mutex_t_bionic *mutex)
{
    if (!cond || !mutex) return EINVAL;

    _cond_t_static_init(cond, NULL);
    _mutex_t_static_init(mutex, NULL);

    return pthread_cond_wait(cond->real_ptr, mutex->real_ptr);
}

int pthread_cond_broadcast_soloader(pthread_cond_t_bionic *cond)
{
    if (!cond) return EINVAL;

    _cond_t_static_init(cond, NULL);

    return pthread_cond_broadcast(cond->real_ptr);
}

int pthread_attr_init_soloader(pthread_attr_t_bionic *attr)
{
    if (!attr) return EINVAL;

    return _attr_t_static_init(attr);
}

int pthread_attr_destroy_soloader(pthread_attr_t_bionic *attr)
{
    if (!attr) return 0;
    if (attr->magic != 0x42424242) return 0;

    int ret = pthread_attr_destroy(attr->real_ptr);
    free(attr->real_ptr);
    attr->magic = 0x0;

    return ret;
}

int pthread_attr_setdetachstate_soloader(pthread_attr_t_bionic *attr, int state)
{
    if (!attr) return -1;
    _attr_t_static_init(attr);
    state = !state; // pthread-embedded has JOINABLE/DETACHED swapped compared to BIONIC...
    return pthread_attr_setdetachstate(attr->real_ptr, state);
}

int pthread_attr_setstacksize_soloader(pthread_attr_t_bionic *attr, size_t stacksize) {
    if (!attr) return -1;
    _attr_t_static_init(attr);
    return pthread_attr_setstacksize(attr->real_ptr, stacksize);
}

int pthread_setschedparam_soloader(pthread_t thread, int policy,
                                   const struct sched_param *param)
{
   return pthread_setschedparam(thread, policy, param);
}

int pthread_getschedparam_soloader(pthread_t thread, int *policy,
                                   struct sched_param *param)
{
    return pthread_getschedparam(thread, policy, param);
}

int pthread_detach_soloader(pthread_t thread)
{
    return pthread_detach(thread);
}

int pthread_equal_soloader(const pthread_t t1, const pthread_t t2)
{
    if (t1 == t2)
        return 1;
    if (!t1 || !t2)
        return 0;
    return pthread_equal(t1, t2);
}

pthread_t pthread_self_soloader()
{
    return pthread_self();
}

int pthread_once_soloader(int *once_control, void (*init_routine)(void)) {
    return pthread_once(once_control, init_routine);
}

#ifndef MAX_TASK_COMM_LEN
#define MAX_TASK_COMM_LEN 16
#endif

int pthread_setname_np_soloader(pthread_t thread, const char* thread_name) {
    if (thread == 0 || thread_name == NULL) {
        return EINVAL;
    }
    size_t thread_name_len = strlen(thread_name);
    if (thread_name_len >= MAX_TASK_COMM_LEN) {
        return ERANGE;
    }

    printf("PTHREAD: pthread_setname_np with name %s for thread:0x%lx\n", thread_name, pthread_self());
    return 0;
}

int sem_destroy_soloader(int * uid) {
    return sem_destroy((sem_t*)uid);
}

int sem_getvalue_soloader (int * uid, int * sval) {
    return sem_getvalue((sem_t*)uid, sval);
}

int sem_init_soloader (int * uid, int pshared, unsigned int value) {
    return sem_init((sem_t*)uid, pshared, value);
}

int sem_post_soloader (int * uid) {
    return sem_post((sem_t*)uid);
}

int sem_timedwait_soloader (int * uid, const struct timespec * abstime) {
    return sem_timedwait((sem_t*)uid, abstime);
}

int sem_trywait_soloader (int * uid) {
    return sem_trywait((sem_t*)uid);
}

int sem_wait_soloader (int * uid) {
    return sem_wait((sem_t*)uid);
}


extern void * _ZNSt9exceptionD2Ev;
extern void * _ZSt17__throw_bad_allocv;
extern void * _ZSt9terminatev;
extern void * _ZdaPv;
extern void * _ZdlPv;
extern void * _Znaj;
extern void * __cxa_allocate_exception;
extern void * __cxa_begin_catch;
extern void * __cxa_end_catch;
extern void * __cxa_free_exception;
extern void * __cxa_rethrow;
extern void * __cxa_throw;
extern void * __gxx_personality_v0;
extern void *_ZNSt8bad_castD1Ev;
extern void *_ZTISt8bad_cast;
extern void *_ZTISt9exception;
extern void *_ZTVN10__cxxabiv117__class_type_infoE;
extern void *_ZTVN10__cxxabiv120__si_class_type_infoE;
extern void *_ZTVN10__cxxabiv121__vmi_class_type_infoE;
extern void *_Znwj;
extern void *__aeabi_atexit;
extern void *__aeabi_d2lz;
extern void *__aeabi_d2ulz;
extern void *__aeabi_dadd;
extern void *__aeabi_dcmpgt;
extern void *__aeabi_dcmplt;
extern void *__aeabi_ddiv;
extern void *__aeabi_dmul;
extern void *__aeabi_f2lz;
extern void *__aeabi_f2ulz;
extern void *__aeabi_i2d;
extern void *__aeabi_idiv;
extern void *__aeabi_idivmod;
extern void *__aeabi_l2d;
extern void *__aeabi_l2f;
extern void *__aeabi_ldivmod;
extern void *__aeabi_memclr;
extern void *__aeabi_memcpy;
extern void *__aeabi_memmove;
extern void *__aeabi_memset4;
extern void *__aeabi_memset8;
extern void *__aeabi_memset;
extern void *__aeabi_ui2d;
extern void *__aeabi_uidiv;
extern void *__aeabi_uidivmod;
extern void *__aeabi_ul2d;
extern void *__aeabi_ul2f;
extern void *__aeabi_uldivmod;
extern void *__aeabi_unwind_cpp_pr0;
extern void *__aeabi_unwind_cpp_pr1;
extern uintptr_t __cxa_atexit;
extern void *__cxa_call_unexpected;
extern void *__cxa_finalize;
extern void *__cxa_guard_acquire;
extern void *__cxa_guard_release;
extern void *__cxa_pure_virtual;
extern void *__gnu_ldivmod_helper;
extern void *__gnu_unwind_frame;
extern void *__srget;
extern void *__stack_chk_guard;
extern void *__swbuf;



int AInputEvent_getDeviceId() {
	//sceClibPrintf("unimpl: AInputEvent_getDeviceId");
	return 0;
}
int AKeyEvent_getFlags() {
	//sceClibPrintf("unimpl: AKeyEvent_getFlags");
	return 0;
}
int AKeyEvent_getMetaState() {
	//sceClibPrintf("unimpl: AKeyEvent_getMetaState");
	return 0;
}
int AMotionEvent_getFlags() {
	//sceClibPrintf("unimpl: AMotionEvent_getFlags");
	return 0;
}
int AMotionEvent_getHistoricalX() {
	printf("unimpl: AMotionEvent_getHistoricalX");
	return 0;
}
int AMotionEvent_getHistoricalY() {
	printf("unimpl: AMotionEvent_getHistoricalY");
	return 0;
}
int AMotionEvent_getHistorySize() {
	//sceClibPrintf("unimpl: AMotionEvent_getHistorySize");
	return 0;
}
int AMotionEvent_getMetaState() {
	//sceClibPrintf("unimpl: AMotionEvent_getMetaState");
	return 0;
}

int AMotionEvent_getEventTime(const struct AInputEvent *motion_event)
{
   return 0;
}

size_t strlen_wrap(const char *s) {
    if(s == NULL) return 0;
	return strlen(s);
}

size_t __strlen_chk(const char *s, size_t s_len) {
    if(s == NULL) return 0;
	return strlen(s);
}


int __vsprintf_chk(char* dest, int flags, size_t dest_len_from_compiler, const char *format, va_list va) {
	return vsprintf(dest, format, va);
}

char *__strcpy_chk(char *dest, const char *src, size_t destlen) {
	return strcpy(dest, src);
}

char *__strcat_chk(char *dest, const char *src, size_t destlen) {
	return strcat(dest, src);
}

int __vsnprintf_chk(char *s, size_t maxlen, int flag, size_t slen, const char *format, va_list args) {
	return vsnprintf(s, maxlen, format, args);
}

void *__memcpy_chk(void *dest, const void *src, size_t len, size_t destlen) {
	return memcpy(dest, src, len);
}

int posix_memalign(void **memptr, size_t alignment, size_t size) {
	*memptr = memalign(alignment, size);
	return 0;
}

char *__strncpy_chk2(char *dst, const char *src, size_t n, size_t dest_len, size_t src_len) {
	return strncpy(dst, src, n);
}

void * __memmove_chk_soloader(void * dest, const void * src, size_t len, size_t destlen) {
  return __memmove_chk(dest, src, len, destlen);
};

void sincos_soloader(double x, double *sin_out, double *cos_out) {
  *sin_out = sin(x);
  *cos_out = cos(x);
}

void sincosf_soloader(float x, float *sin_out, float *cos_out) {
  *sin_out = sinf(x);
  *cos_out = cosf(x);
}

#include <string.h>
#include <stdlib.h>

EGLBoolean eglInitialize_soloader(EGLDisplay dpy, EGLint *major, EGLint *minor) {
    printf("eglInitialize_soloader(0x%lx)\n", (uintptr_t)dpy);

    if (major) *major = 2;
    if (minor) *minor = 2;

    return EGL_TRUE;
}

EGLBoolean eglQueryContext_soloader(EGLDisplay dpy, EGLContext ctx, EGLint attribute,
                           EGLint *value) {
    EGLBoolean ret = EGL_TRUE;
    switch (attribute) {
        case EGL_CONFIG_ID:
            *value = 0;
            break;
        case EGL_CONTEXT_CLIENT_TYPE:
            *value = EGL_OPENGL_ES_API;
            break;
        case EGL_CONTEXT_CLIENT_VERSION:
            *value = 2;
            break;
        case EGL_RENDER_BUFFER:
            *value = EGL_BACK_BUFFER;
            break;
        default:
            fprintf(stderr, "eglQueryContext_soloader / EGL_BAD_ATTRIBUTE: 0x%x\n", attribute);
            ret = EGL_FALSE;
            break;
    }

    return ret;
}


EGLBoolean eglQuerySurface_soloader(EGLDisplay dpy, EGLSurface eglSurface,
                           EGLint attribute, EGLint *value) {
    EGLBoolean ret = EGL_TRUE;
    switch (attribute) {
        case EGL_CONFIG_ID:
            *value = 0;
            break;
        case EGL_WIDTH:
            *value = 960;
            break;
        case EGL_HEIGHT:
            *value = 544;
            break;
        case EGL_TEXTURE_FORMAT:
            *value = EGL_TEXTURE_RGBA;
            break;
        case EGL_TEXTURE_TARGET:
            *value = EGL_TEXTURE_2D;
            break;
        case EGL_SWAP_BEHAVIOR:
            *value = EGL_BUFFER_PRESERVED;
            break;
        case EGL_LARGEST_PBUFFER:
        case EGL_MIPMAP_TEXTURE:
            *value = EGL_FALSE;
            break;
        case EGL_MIPMAP_LEVEL:
            *value = 0;
            break;
        case EGL_MULTISAMPLE_RESOLVE:
            // ignored when creating the surface, return default
            *value = EGL_MULTISAMPLE_RESOLVE_DEFAULT;
            break;
        case EGL_HORIZONTAL_RESOLUTION:
        case EGL_VERTICAL_RESOLUTION:
            *value = 220 * EGL_DISPLAY_SCALING; // VITA DPI is 220
            break;
        case EGL_PIXEL_ASPECT_RATIO:
            // Please don't ask why * EGL_DISPLAY_SCALING, the document says it
            *value = 960 / 544 * EGL_DISPLAY_SCALING;
            break;
        case EGL_RENDER_BUFFER:
            *value = EGL_BACK_BUFFER;
            break;
        case EGL_VG_COLORSPACE:
            // ignored when creating the surface, return default
            *value = EGL_VG_COLORSPACE_sRGB;
            break;
        case EGL_VG_ALPHA_FORMAT:
            // ignored when creating the surface, return default
            *value = EGL_VG_ALPHA_FORMAT_NONPRE;
            break;
        case EGL_TIMESTAMPS_ANDROID:
            *value = EGL_FALSE;
            break;
        default:
            fprintf(stderr, "eglQuerySurface_soloader / EGL_BAD_ATTRIBUTE: 0x%x\n", attribute);
            ret = EGL_FALSE;
            break;
    }

    return ret;
}


EGLBoolean eglGetConfigAttrib_soloader(EGLDisplay display, EGLConfig config,
                              EGLint attribute, EGLint * value) {
    switch (attribute) {
        case EGL_ALPHA_SIZE: {
            *value = 8;
            break;
        }
        case EGL_ALPHA_MASK_SIZE: {
            *value = 8;
            break;
        }
        case EGL_BIND_TO_TEXTURE_RGB: {
            *value = EGL_TRUE;
            break;
        }
        case EGL_BIND_TO_TEXTURE_RGBA: {
            *value = EGL_TRUE;
            break;
        }
        case EGL_BLUE_SIZE: {
            *value = 8;
            break;
        }
        case EGL_BUFFER_SIZE: {
            *value = 32;
            break;
        }
        case EGL_COLOR_BUFFER_TYPE: {
            *value = EGL_RGB_BUFFER;
            break;
        }
        case EGL_CONFIG_CAVEAT: {
            *value = EGL_NONE;
            break;
        }
        case EGL_CONFIG_ID: {
            *value = 0;
            break;
        }
        case EGL_CONFORMANT: {
            *value = 0;
            break;
        }
        case EGL_DEPTH_SIZE: {
            *value = 24;
            break;
        }
        case EGL_GREEN_SIZE: {
            *value = 8;
            break;
        }
        case EGL_LEVEL: {
            *value = 0;
            break;
        }
        case EGL_LUMINANCE_SIZE: {
            *value = 0;
            break;
        }
        case EGL_MAX_PBUFFER_WIDTH: {
            *value = 0;
            break;
        }
        case EGL_MAX_PBUFFER_HEIGHT: {
            *value = 0;
            break;
        }
        case EGL_MAX_PBUFFER_PIXELS: {
            *value = 0;
            break;
        }
        case EGL_MAX_SWAP_INTERVAL: {
            *value = 0;
            break;
        }
        case EGL_MIN_SWAP_INTERVAL: {
            *value = 0;
            break;
        }
        case EGL_NATIVE_RENDERABLE: {
            *value = 0;
            break;
        }
        case EGL_NATIVE_VISUAL_ID: {
            *value = 0;
            break;
        }
        case EGL_NATIVE_VISUAL_TYPE: {
            *value = 0;
            break;
        }
        case EGL_RED_SIZE: {
            *value = 8;
            break;
        }
        case EGL_RENDERABLE_TYPE: {
            *value = EGL_OPENGL_ES_BIT | EGL_OPENGL_ES2_BIT | EGL_OPENGL_BIT;
            break;
        }
        case EGL_SAMPLE_BUFFERS: {
            *value = 0;
            break;
        }
        case EGL_SAMPLES: {
            *value = 0;
            break;
        }
        case EGL_STENCIL_SIZE: {
            *value = 8;
            break;
        }
        case EGL_SURFACE_TYPE: {
            *value = 0 | EGL_WINDOW_BIT;
            break;
        }
        case EGL_TRANSPARENT_TYPE: {
            *value = 0;
            break;
        }
        case EGL_TRANSPARENT_RED_VALUE: {
            *value = 0;
            break;
        }
        case EGL_TRANSPARENT_GREEN_VALUE: {
            *value = 0;
            break;
        }
        case EGL_TRANSPARENT_BLUE_VALUE: {
            *value = 0;
            break;
        }
        default:
            fprintf(stderr, "eglGetConfigAttrib_soloader / EGL_BAD_ATTRIBUTE: 0x%x\n", attribute);
            return EGL_FALSE;
    }
    return EGL_TRUE;
}

EGLBoolean eglChooseConfig_soloader(EGLDisplay dpy, const EGLint *attrib_list,
                           EGLConfig *configs, EGLint config_size,
                           EGLint *num_config) {
    if (!num_config) {
        return EGL_BAD_PARAMETER;
    }

    if (!configs) {
        *num_config = 1;
        return EGL_TRUE;
    }

    *configs = strdup("conf");
    *num_config = 1;

    return EGL_TRUE;
}

EGLContext eglCreateContext_soloader(EGLDisplay dpy, EGLConfig config,
                            EGLContext share_context,
                            const EGLint *attrib_list) {
    // Just something that is a valid pointer which can be freed later
    return strdup("ctx");
}

EGLSurface eglCreateWindowSurface_soloader(EGLDisplay dpy, EGLConfig config,
                                  void * win, const EGLint *attrib_list) {
    // Just something that is a valid pointer which can be freed later
    return strdup("surface");
}

EGLBoolean eglMakeCurrent_soloader(EGLDisplay dpy, EGLSurface draw, EGLSurface read,
                          EGLContext ctx) {
    return EGL_TRUE;
}

EGLBoolean eglDestroyContext_soloader (EGLDisplay dpy, EGLContext ctx) {
    if (ctx) free(ctx);
    return EGL_TRUE;
}

EGLBoolean eglDestroySurface_soloader (EGLDisplay dpy, EGLSurface surface) {
    if (surface) free(surface);
    return EGL_TRUE;
}

EGLBoolean eglTerminate_soloader(EGLDisplay dpy) {
    return EGL_TRUE;
}

EGLContext eglGetCurrentContext_soloader (void) {
    return strdup("ctx");
}

char const * eglQueryString_soloader(EGLDisplay display, EGLint name) {
    switch (name) {
    case EGL_CLIENT_APIS:
        return "OpenGL OpenGL_ES";
    case EGL_VENDOR:
        return "Fancy2209";
    case EGL_VERSION:
        return "2.2";
    case EGL_EXTENSIONS:
        return "EGL_KHR_image "
               "EGL_KHR_image_base "
               "EGL_KHR_image_pixmap "
               "EGL_KHR_gl_texture_2D_image "
               "EGL_KHR_gl_texture_cubemap_image "
               "EGL_KHR_gl_renderbuffer_image "
               "EGL_KHR_fence_sync "
               "EGL_NV_system_time "
               "EGL_ANDROID_image_native_buffer ";
    default:
        return NULL;
    }
}

EGLBoolean eglGetConfigs_soloader(EGLDisplay display, EGLConfig * configs,
                         EGLint config_size, EGLint * num_config) {
    if (!num_config) {
        fprintf(stderr, "eglGetConfigs_soloader / EGL_BAD_PARAMETER\n");
        return EGL_FALSE;
    }

    if (configs && config_size > 0) {
        *configs = strdup("conf");
    }

    *num_config = 1;

    return EGL_TRUE;
}

// Wrappers because glad seems to be drunk
#include "glad/gles1.h"
void glActiveTexture_soloader(GLenum texture) { glActiveTexture(texture); }
void glAlphaFunc_soloader(GLenum func, GLfloat ref) { glAlphaFunc(func, ref); }
void glAlphaFuncx_soloader(GLenum func, GLfixed ref) { glAlphaFuncx(func, ref); }
void glBindBuffer_soloader(GLenum target, GLuint buffer) { glBindBuffer(target, buffer); }
void glBindTexture_soloader(GLenum target, GLuint texture) { glBindTexture(target, texture); }
void glBlendFunc_soloader(GLenum sfactor, GLenum dfactor) { glBlendFunc(sfactor, dfactor); }
void glBufferData_soloader(GLenum target, GLsizeiptr size, const void * data, GLenum usage) { glBufferData(target, size, data, usage); }
void glBufferSubData_soloader(GLenum target, GLintptr offset, GLsizeiptr size, const void * data) { glBufferSubData(target, offset, size, data); }
void glClear_soloader(GLbitfield mask) { glClear(mask); }
void glClearColor_soloader(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha) { glClearColor(red, green, blue, alpha); }
void glClearColorx_soloader(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha) { glClearColorx(red, green, blue, alpha); }
void glClearDepthf_soloader(GLfloat d) { glClearDepthf(d); }
void glClearDepthx_soloader(GLfixed depth) { glClearDepthx(depth); }
void glClearStencil_soloader(GLint s) { glClearStencil(s); }
void glClientActiveTexture_soloader(GLenum texture) { glClientActiveTexture(texture); }
void glClipPlanef_soloader(GLenum p, const GLfloat * eqn) { glClipPlanef(p, eqn); }
void glClipPlanex_soloader(GLenum plane, const GLfixed * equation) { glClipPlanex(plane, equation); }
void glColor4f_soloader(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha) { glColor4f(red, green, blue, alpha); }
void glColor4ub_soloader(GLubyte red, GLubyte green, GLubyte blue, GLubyte alpha) { glColor4ub(red, green, blue, alpha); }
void glColor4x_soloader(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha) { glColor4x(red, green, blue, alpha); }
void glColorMask_soloader(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha) { glColorMask(red, green, blue, alpha); }
void glColorPointer_soloader(GLint size, GLenum type, GLsizei stride, const void * pointer) { glColorPointer(size, type, stride, pointer); }
void glCompressedTexImage2D_soloader(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const void * data) { glCompressedTexImage2D(target, level, internalformat, width, height, border, imageSize, data); }
void glCompressedTexSubImage2D_soloader(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const void * data) { glCompressedTexSubImage2D(target, level, xoffset, yoffset, width, height, format, imageSize, data); }
void glCopyTexImage2D_soloader(GLenum target, GLint level, GLenum internalformat, GLint x, GLint y, GLsizei width, GLsizei height, GLint border) { glCopyTexImage2D(target, level, internalformat, x, y, width, height, border); }
void glCopyTexSubImage2D_soloader(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint x, GLint y, GLsizei width, GLsizei height) { glCopyTexSubImage2D(target, level, xoffset, yoffset, x, y, width, height); }
void glCullFace_soloader(GLenum mode) { glCullFace(mode); }
void glDeleteBuffers_soloader(GLsizei n, const GLuint * buffers) { glDeleteBuffers(n, buffers); }
void glDeleteTextures_soloader(GLsizei n, const GLuint * textures) { glDeleteTextures(n, textures); }
void glDepthFunc_soloader(GLenum func) { glDepthFunc(func); }
void glDepthMask_soloader(GLboolean flag) { glDepthMask(flag); }
void glDepthRangef_soloader(GLfloat n, GLfloat f) { glDepthRangef(n, f); }
void glDepthRangex_soloader(GLfixed n, GLfixed f) { glDepthRangex(n, f); }
void glDisable_soloader(GLenum cap) { glDisable(cap); }
void glDisableClientState_soloader(GLenum array) { glDisableClientState(array); }
void glDrawArrays_soloader(GLenum mode, GLint first, GLsizei count) { glDrawArrays(mode, first, count); }
void glDrawElements_soloader(GLenum mode, GLsizei count, GLenum type, const void * indices) { glDrawElements(mode, count, type, indices); }
void glEnable_soloader(GLenum cap) { glEnable(cap); }
void glEnableClientState_soloader(GLenum array) { glEnableClientState(array); }
void glFinish_soloader(void) { glFinish(); }
void glFlush_soloader(void) { glFlush(); }
void glFogf_soloader(GLenum pname, GLfloat param) { glFogf(pname, param); }
void glFogfv_soloader(GLenum pname, const GLfloat * params) { glFogfv(pname, params); }
void glFogx_soloader(GLenum pname, GLfixed param) { glFogx(pname, param); }
void glFogxv_soloader(GLenum pname, const GLfixed * param) { glFogxv(pname, param); }
void glFrontFace_soloader(GLenum mode) { glFrontFace(mode); }
void glFrustumf_soloader(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f) { glFrustumf(l, r, b, t, n, f); }
void glFrustumx_soloader(GLfixed l, GLfixed r, GLfixed b, GLfixed t, GLfixed n, GLfixed f) { glFrustumx(l, r, b, t, n, f); }
void glGenBuffers_soloader(GLsizei n, GLuint * buffers) { glGenBuffers(n, buffers); }
void glGenTextures_soloader(GLsizei n, GLuint * textures) { glGenTextures(n, textures); }
void glGetBooleanv_soloader(GLenum pname, GLboolean * data) { glGetBooleanv(pname, data); }
void glGetBufferParameteriv_soloader(GLenum target, GLenum pname, GLint * params) { glGetBufferParameteriv(target, pname, params); }
void glGetClipPlanef_soloader(GLenum plane, GLfloat * equation) { glGetClipPlanef(plane, equation); }
void glGetClipPlanex_soloader(GLenum plane, GLfixed * equation) { glGetClipPlanex(plane, equation); }
GLenum glGetError_soloader(void) { return glGetError(); }
void glGetFixedv_soloader(GLenum pname, GLfixed * data) { glGetFixedv(pname, data); }
void glGetFloatv_soloader(GLenum pname, GLfloat * data) { glGetFloatv(pname, data); }
void glGetIntegerv_soloader(GLenum pname, GLint * data) { glGetIntegerv(pname, data); }
void glGetLightfv_soloader(GLenum light, GLenum pname, GLfloat * params) { glGetLightfv(light, pname, params); }
void glGetLightxv_soloader(GLenum light, GLenum pname, GLfixed * params) { glGetLightxv(light, pname, params); }
void glGetMaterialfv_soloader(GLenum face, GLenum pname, GLfloat * params) { glGetMaterialfv(face, pname, params); }
void glGetMaterialxv_soloader(GLenum face, GLenum pname, GLfixed * params) { glGetMaterialxv(face, pname, params); }
void glGetPointerv_soloader(GLenum pname, void ** params) { glGetPointerv(pname, params); }
const char* glGetString_soloader(GLenum name) { return glGetString(name); }
GLbool glIsBuffer_soloader(GLuint buffer) { return glIsBuffer(buffer); }
GLbool glIsEnabled_soloader(GLenum cap) { return glIsEnabled(cap); }
GLbool glIsTexture_soloader(GLuint texture) { return glIsTexture(texture); }
void glGetTexEnvfv_soloader(GLenum target, GLenum pname, GLfloat * params) { glGetTexEnvfv(target, pname, params); }
void glGetTexEnviv_soloader(GLenum target, GLenum pname, GLint * params) { glGetTexEnviv(target, pname, params); }
void glGetTexEnvxv_soloader(GLenum target, GLenum pname, GLfixed * params) { glGetTexEnvxv(target, pname, params); }
void glGetTexParameterfv_soloader(GLenum target, GLenum pname, GLfloat * params) { glGetTexParameterfv(target, pname, params); }
void glGetTexParameteriv_soloader(GLenum target, GLenum pname, GLint * params) { glGetTexParameteriv(target, pname, params); }
void glGetTexParameterxv_soloader(GLenum target, GLenum pname, GLfixed * params) { glGetTexParameterxv(target, pname, params); }
void glHint_soloader(GLenum target, GLenum mode) { glHint(target, mode); }
void glLightModelf_soloader(GLenum pname, GLfloat param) { glLightModelf(pname, param); }
void glLightModelfv_soloader(GLenum pname, const GLfloat * params) { glLightModelfv(pname, params); }
void glLightModelx_soloader(GLenum pname, GLfixed param) { glLightModelx(pname, param); }
void glLightModelxv_soloader(GLenum pname, const GLfixed * param) { glLightModelxv(pname, param); }
void glLightf_soloader(GLenum light, GLenum pname, GLfloat param) { glLightf(light, pname, param); }
void glLightfv_soloader(GLenum light, GLenum pname, const GLfloat * params) { glLightfv(light, pname, params); }
void glLightx_soloader(GLenum light, GLenum pname, GLfixed param) { glLightx(light, pname, param); }
void glLightxv_soloader(GLenum light, GLenum pname, const GLfixed * params) { glLightxv(light, pname, params); }
void glLineWidth_soloader(GLfloat width) { glLineWidth(width); }
void glLineWidthx_soloader(GLfixed width) { glLineWidthx(width); }
void glLoadIdentity_soloader(void) { glLoadIdentity(); }
void glLoadMatrixf_soloader(const GLfloat * m) { glLoadMatrixf(m); }
void glLoadMatrixx_soloader(const GLfixed * m) { glLoadMatrixx(m); }
void glLogicOp_soloader(GLenum opcode) { glLogicOp(opcode); }
void glMaterialf_soloader(GLenum face, GLenum pname, GLfloat param) { glMaterialf(face, pname, param); }
void glMaterialfv_soloader(GLenum face, GLenum pname, const GLfloat * params) { glMaterialfv(face, pname, params); }
void glMaterialx_soloader(GLenum face, GLenum pname, GLfixed param) { glMaterialx(face, pname, param); }
void glMaterialxv_soloader(GLenum face, GLenum pname, const GLfixed * param) { glMaterialxv(face, pname, param); }
void glMatrixMode_soloader(GLenum mode) { glMatrixMode(mode); }
void glMultMatrixf_soloader(const GLfloat * m) { glMultMatrixf(m); }
void glMultMatrixx_soloader(const GLfixed * m) { glMultMatrixx(m); }
void glMultiTexCoord4f_soloader(GLenum target, GLfloat s, GLfloat t, GLfloat r, GLfloat q) { glMultiTexCoord4f(target, s, t, r, q); }
void glMultiTexCoord4x_soloader(GLenum texture, GLfixed s, GLfixed t, GLfixed r, GLfixed q) { glMultiTexCoord4x(texture, s, t, r, q); }
void glNormal3f_soloader(GLfloat nx, GLfloat ny, GLfloat nz) { glNormal3f(nx, ny, nz); }
void glNormal3x_soloader(GLfixed nx, GLfixed ny, GLfixed nz) { glNormal3x(nx, ny, nz); }
void glNormalPointer_soloader(GLenum type, GLsizei stride, const void * pointer) { glNormalPointer(type, stride, pointer); }
void glOrthof_soloader(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f) { glOrthof(l, r, b, t, n, f); }
void glOrthox_soloader(GLfixed l, GLfixed r, GLfixed b, GLfixed t, GLfixed n, GLfixed f) { glOrthox(l, r, b, t, n, f); }
void glPixelStorei_soloader(GLenum pname, GLint param) { glPixelStorei(pname, param); }
void glPointParameterf_soloader(GLenum pname, GLfloat param) { glPointParameterf(pname, param); }
void glPointParameterfv_soloader(GLenum pname, const GLfloat * params) { glPointParameterfv(pname, params); }
void glPointParameterx_soloader(GLenum pname, GLfixed param) { glPointParameterx(pname, param); }
void glPointParameterxv_soloader(GLenum pname, const GLfixed * params) { glPointParameterxv(pname, params); }
void glPointSize_soloader(GLfloat size) { glPointSize(size); }
void glPointSizex_soloader(GLfixed size) { glPointSizex(size); }
void glPolygonOffset_soloader(GLfloat factor, GLfloat units) { glPolygonOffset(factor, units); }
void glPolygonOffsetx_soloader(GLfixed factor, GLfixed units) { glPolygonOffsetx(factor, units); }
void glPopMatrix_soloader(void) { glPopMatrix(); }
void glPushMatrix_soloader(void) { glPushMatrix(); }
void glReadPixels_soloader(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void * pixels) { glReadPixels(x, y, width, height, format, type, pixels); }
void glRotatef_soloader(GLfloat angle, GLfloat x, GLfloat y, GLfloat z) { glRotatef(angle, x, y, z); }
void glRotatex_soloader(GLfixed angle, GLfixed x, GLfixed y, GLfixed z) { glRotatex(angle, x, y, z); }
void glSampleCoverage_soloader(GLfloat value, GLboolean invert) { glSampleCoverage(value, invert); }
void glSampleCoveragex_soloader(GLclampx value, GLboolean invert) { glSampleCoveragex(value, invert); }
void glScalef_soloader(GLfloat x, GLfloat y, GLfloat z) { glScalef(x, y, z); }
void glScalex_soloader(GLfixed x, GLfixed y, GLfixed z) { glScalex(x, y, z); }
void glScissor_soloader(GLint x, GLint y, GLsizei width, GLsizei height) { glScissor(x, y, width, height); }
void glShadeModel_soloader(GLenum mode) { glShadeModel(mode); }
void glStencilFunc_soloader(GLenum func, GLint ref, GLuint mask) { glStencilFunc(func, ref, mask); }
void glStencilMask_soloader(GLuint mask) { glStencilMask(mask); }
void glStencilOp_soloader(GLenum fail, GLenum zfail, GLenum zpass) { glStencilOp(fail, zfail, zpass); }
void glTexCoordPointer_soloader(GLint size, GLenum type, GLsizei stride, const void * pointer) { glTexCoordPointer(size, type, stride, pointer); }
void glTexEnvf_soloader(GLenum target, GLenum pname, GLfloat param) { glTexEnvf(target, pname, param); }
void glTexEnvfv_soloader(GLenum target, GLenum pname, const GLfloat * params) { glTexEnvfv(target, pname, params); }
void glTexEnvi_soloader(GLenum target, GLenum pname, GLint param) { glTexEnvi(target, pname, param); }
void glTexEnviv_soloader(GLenum target, GLenum pname, const GLint * params) { glTexEnviv(target, pname, params); }
void glTexEnvx_soloader(GLenum target, GLenum pname, GLfixed param) { glTexEnvx(target, pname, param); }
void glTexEnvxv_soloader(GLenum target, GLenum pname, const GLfixed * params) { glTexEnvxv(target, pname, params); }
void glTexImage2D_soloader(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void * pixels) { glTexImage2D(target, level, internalformat, width, height, border, format, type, pixels); }
void glTexParameterf_soloader(GLenum target, GLenum pname, GLfloat param) { glTexParameterf(target, pname, param); }
void glTexParameterfv_soloader(GLenum target, GLenum pname, const GLfloat * params) { glTexParameterfv(target, pname, params); }
void glTexParameteri_soloader(GLenum target, GLenum pname, GLint param) { glTexParameteri(target, pname, param); }
void glTexParameteriv_soloader(GLenum target, GLenum pname, const GLint * params) { glTexParameteriv(target, pname, params); }
void glTexParameterx_soloader(GLenum target, GLenum pname, GLfixed param) { glTexParameterx(target, pname, param); }
void glTexParameterxv_soloader(GLenum target, GLenum pname, const GLfixed * params) { glTexParameterxv(target, pname, params); }
void glTexSubImage2D_soloader(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void * pixels) { glTexSubImage2D(target, level, xoffset, yoffset, width, height, format, type, pixels); }
void glTranslatef_soloader(GLfloat x, GLfloat y, GLfloat z) { glTranslatef(x, y, z); }
void glTranslatex_soloader(GLfixed x, GLfixed y, GLfixed z) { glTranslatex(x, y, z); }
void glVertexPointer_soloader(GLint size, GLenum type, GLsizei stride, const void * pointer) { glVertexPointer(size, type, stride, pointer); }
void glViewport_soloader(GLint x, GLint y, GLsizei width, GLsizei height) { glViewport(x, y, width, height); }


// import table

DynLibFunction dynlib_functions[] = {
    {"__sF", (uintptr_t)&fake_sF},
    {"__cxa_atexit", (uintptr_t)&__cxa_atexit},

    {"stderr", (uintptr_t)&stderr_fake},

    { "AAsset_close", (uintptr_t)&AAsset_close },
    { "AAsset_getLength", (uintptr_t)&AAsset_getLength },
    //{ "AAsset_getRemainingLength", (uintptr_t)&AAsset_getRemainingLength },
    { "AAsset_read", (uintptr_t)&AAsset_read },
    { "AAsset_seek", (uintptr_t)&AAsset_seek },
    //{ "AAsset_openFileDescriptor", (uintptr_t)&AAsset_openFileDescriptor },
    //{ "AAssetDir_close", (uintptr_t)&AAssetDir_close },
    //{ "AAssetDir_getNextFileName", (uintptr_t)&AAssetDir_getNextFileName },
    { "AAssetManager_fromJava", (uintptr_t)&ret1 },
    { "AAssetManager_open", (uintptr_t)&AAssetManager_open },
    //{ "AAssetManager_openDir", (uintptr_t)&AAssetManager_openDir },

    {"AMotionEvent_getAxisValue", (uintptr_t)&AMotionEvent_getAxisValue},
    {"AInputEvent_getType", (uintptr_t)&AInputEvent_getType},
    {"AInputEvent_getSource", (uintptr_t)&AInputEvent_getSource},
    {"AKeyEvent_getKeyCode", (uintptr_t)&AKeyEvent_getKeyCode},
    {"AKeyEvent_getAction", (uintptr_t)&AKeyEvent_getAction},

    {"ANativeWindow_setBuffersGeometry", (uintptr_t)&ANativeWindow_setBuffersGeometry},
    {"AConfiguration_getDensity", (uintptr_t)&AConfiguration_getDensity},
    {"AConfiguration_getLanguage", (uintptr_t)&AConfiguration_getLanguage},
    {"AConfiguration_getScreenSize", (uintptr_t)&AConfiguration_getScreenSize},
    {"ALooper_pollAll", (uintptr_t)&ALooper_pollAll},
    {"ANativeActivity_finish", (uintptr_t)&ANativeActivity_finish},
    {"AMotionEvent_getAction", (uintptr_t)&AMotionEvent_getAction},
    {"AMotionEvent_getEventTime", (uintptr_t)&AMotionEvent_getEventTime},
    {"AMotionEvent_getX", (uintptr_t)&AMotionEvent_getX},
    {"AMotionEvent_getY", (uintptr_t)&AMotionEvent_getY},
    {"AMotionEvent_getPointerId", (uintptr_t)&AMotionEvent_getPointerId},
    {"AMotionEvent_getPointerCount", (uintptr_t)&AMotionEvent_getPointerCount},
    {"AInputQueue_detachLooper", (uintptr_t)&AInputQueue_detachLooper},
    {"AInputQueue_attachLooper", (uintptr_t)&AInputQueue_attachLooper},
    {"AConfiguration_fromAssetManager", (uintptr_t)&AConfiguration_fromAssetManager},
    {"AConfiguration_getCountry", (uintptr_t)&AConfiguration_getCountry},
    {"AConfiguration_new", (uintptr_t)&AConfiguration_new},
    {"ALooper_prepare", (uintptr_t)&ALooper_prepare},
    {"ALooper_addFd", (uintptr_t)&ALooper_addFd},
    {"AConfiguration_delete", (uintptr_t)&AConfiguration_delete},
    {"AInputQueue_getEvent", (uintptr_t)&AInputQueue_getEvent},
    {"AInputQueue_finishEvent", (uintptr_t)&AInputQueue_finishEvent},
    {"AInputQueue_preDispatchEvent", (uintptr_t)&AInputQueue_preDispatchEvent},
    
    {"SL_IID_ANDROIDSIMPLEBUFFERQUEUE", (uintptr_t)&SL_IID_ANDROIDSIMPLEBUFFERQUEUE},
    {"SL_IID_PLAY", (uintptr_t)&SL_IID_PLAY},
    {"SL_IID_VOLUME", (uintptr_t)&SL_IID_VOLUME},
    {"SL_IID_ENGINE", (uintptr_t)&SL_IID_ENGINE},
    {"SL_IID_ENVIRONMENTALREVERB", (uintptr_t)&SL_IID_ENVIRONMENTALREVERB},
    {"SL_IID_SEEK", (uintptr_t)&SL_IID_SEEK},
    {"slCreateEngine", (uintptr_t)&slCreateEngine},


    // Not sure how important this is. Used in some init_array.

    // Pthread
    { "pthread_attr_destroy", (uintptr_t)&pthread_attr_destroy_soloader },
    { "pthread_attr_init", (uintptr_t) &pthread_attr_init_soloader },
    { "pthread_attr_setdetachstate", (uintptr_t) &pthread_attr_setdetachstate_soloader },
    { "pthread_attr_setstacksize", (uintptr_t) &pthread_attr_setstacksize_soloader },
    { "pthread_attr_setschedparam", (uintptr_t) &pthread_setschedparam_soloader },

    { "pthread_cond_broadcast", (uintptr_t) &pthread_cond_broadcast_soloader },
    { "pthread_cond_destroy", (uintptr_t) &pthread_cond_destroy_soloader },
    { "pthread_cond_init", (uintptr_t) &pthread_cond_init_soloader },
    { "pthread_cond_signal", (uintptr_t) &pthread_cond_signal_soloader },
    { "pthread_cond_timedwait", (uintptr_t) &pthread_cond_timedwait_soloader },
    { "pthread_cond_wait", (uintptr_t) &pthread_cond_wait_soloader },

    { "pthread_create", (uintptr_t) &pthread_create_soloader },
    { "pthread_detach", (uintptr_t) &pthread_detach_soloader },
    { "pthread_equal", (uintptr_t) &pthread_equal_soloader },
    { "pthread_exit", (uintptr_t)&pthread_exit },
    { "pthread_getschedparam", (uintptr_t) &pthread_getschedparam_soloader },
    { "pthread_getspecific", (uintptr_t)&pthread_getspecific },
    { "pthread_join", (uintptr_t) &pthread_join_soloader },
    { "pthread_key_create", (uintptr_t)&pthread_key_create },
    { "pthread_key_delete", (uintptr_t)&pthread_key_delete },
    { "pthread_kill", (uintptr_t)&pthread_kill_soloader },

    { "pthread_mutex_destroy", (uintptr_t) &pthread_mutex_destroy_soloader },
    { "pthread_mutex_init", (uintptr_t) &pthread_mutex_init_soloader },
    { "pthread_mutex_lock", (uintptr_t) &pthread_mutex_lock_soloader },
    { "pthread_mutex_trylock", (uintptr_t) &pthread_mutex_trylock_soloader },
    { "pthread_mutex_unlock", (uintptr_t) &pthread_mutex_unlock_soloader },
    { "pthread_mutexattr_destroy", (uintptr_t) &pthread_mutexattr_destroy_soloader },
    { "pthread_mutexattr_init", (uintptr_t) &pthread_mutexattr_init_soloader },
    { "pthread_mutexattr_settype", (uintptr_t) &pthread_mutexattr_settype_soloader },
    { "pthread_mutexattr_setpshared", (uintptr_t) &pthread_mutexattr_settype_soloader },
    { "pthread_once", (uintptr_t)&pthread_once_soloader },

    { "pthread_self", (uintptr_t) &pthread_self_soloader },
    { "pthread_setname_np", (uintptr_t) &pthread_setname_np_soloader },
    { "pthread_setschedparam", (uintptr_t) &pthread_setschedparam_soloader },
    { "pthread_setspecific", (uintptr_t)&pthread_setspecific },
    { "pthread_sigmask", (uintptr_t)&ret0 },

    { "sem_destroy", (uintptr_t) &sem_destroy_soloader },
    { "sem_getvalue", (uintptr_t) &sem_getvalue_soloader },
    { "sem_init", (uintptr_t) &sem_init_soloader },
    { "sem_post", (uintptr_t) &sem_post_soloader },
    { "sem_timedwait", (uintptr_t) &sem_timedwait_soloader },
    { "sem_trywait", (uintptr_t) &sem_trywait_soloader },
    { "sem_wait", (uintptr_t) &sem_wait_soloader },

    { "sched_get_priority_max", (uintptr_t)&sched_get_priority_max },
    { "sched_get_priority_min", (uintptr_t)&sched_get_priority_min },
    { "sched_yield", (uintptr_t)&sched_yield },

    {"sched_get_priority_min", (uintptr_t)&retm1},

    {"__android_log_print", (uintptr_t)__android_log_print},

    {"__errno", (uintptr_t)&__errno_location_fake},

    {"__stack_chk_fail", (uintptr_t)&__stack_chk_fail},
    // freezes with real __stack_chk_guard
    {"__stack_chk_guard", (uintptr_t)&__stack_chk_guard_fake},

    {"_ctype_", (uintptr_t)&__ctype_},

    // TODO: use math neon?
    {"acos", (uintptr_t)&acos},
    {"acosf", (uintptr_t)&acosf},
    {"asinf", (uintptr_t)&asinf},
    {"atan2f", (uintptr_t)&atan2f},
    {"atanf", (uintptr_t)&atanf},
    {"cos", (uintptr_t)&cos},
    {"cosf", (uintptr_t)&cosf},
    {"exp", (uintptr_t)&exp},
    {"floor", (uintptr_t)&floor},
    {"floorf", (uintptr_t)&floorf},
    {"fmod", (uintptr_t)&fmod},
    {"fmodf", (uintptr_t)&fmodf},
    {"log", (uintptr_t)&log},
    {"log10f", (uintptr_t)&log10f},
    {"pow", (uintptr_t)&pow},
    {"powf", (uintptr_t)&powf},
    {"sin", (uintptr_t)&sin},
    {"sinf", (uintptr_t)&sinf},
    {"tan", (uintptr_t)&tan},
    {"tanf", (uintptr_t)&tanf},
    {"sqrt", (uintptr_t)&sqrt},
    {"sqrtf", (uintptr_t)&sqrtf},

    {"atoi", (uintptr_t)&atoi},
    {"atof", (uintptr_t)&atof},
    {"isspace", (uintptr_t)&isspace},
    {"tolower", (uintptr_t)&tolower},
    {"towlower", (uintptr_t)&towlower},
    {"toupper", (uintptr_t)&toupper},
    {"towupper", (uintptr_t)&towupper},

    {"calloc", (uintptr_t)&calloc},
    {"free", (uintptr_t)&free},
    {"malloc", (uintptr_t)&malloc},
    {"realloc", (uintptr_t)&realloc},

    {"clock_gettime", (uintptr_t)&clock_gettime},
    {"gettimeofday", (uintptr_t)&gettimeofday},
    {"time", (uintptr_t)&time},
    {"asctime", (uintptr_t)&asctime},
    {"localtime", (uintptr_t)&localtime},
    {"localtime_r", (uintptr_t)&localtime_r},
    {"strftime", (uintptr_t)&strftime},

    { "eglBindAPI", (uintptr_t)&eglBindAPI },
    { "eglChooseConfig", (uintptr_t)&eglChooseConfig_soloader },
    { "eglCreateContext", (uintptr_t)&eglCreateContext_soloader },
    { "eglCreateWindowSurface", (uintptr_t)&eglCreateWindowSurface_soloader },
    { "eglDestroyContext", (uintptr_t)&eglDestroyContext_soloader },
    { "eglDestroySurface", (uintptr_t)&eglDestroySurface_soloader },
    { "eglGetConfigAttrib", (uintptr_t)&eglGetConfigAttrib_soloader },
    { "eglGetConfigs", (uintptr_t)&eglGetConfigs_soloader },
    { "eglGetCurrentContext", (uintptr_t)&eglGetCurrentContext_soloader },
    { "eglGetDisplay", (uintptr_t)&eglGetDisplay },
    { "eglGetError", (uintptr_t)&eglGetError },
    { "eglGetProcAddress", (uintptr_t)&eglGetProcAddress },
    { "eglInitialize", (uintptr_t)&eglInitialize_soloader },
    { "eglMakeCurrent", (uintptr_t)&eglMakeCurrent_soloader },
    { "eglQueryContext", (uintptr_t)&eglQueryContext_soloader },
    { "eglQueryString", (uintptr_t)&eglQueryString_soloader },
    { "eglQuerySurface", (uintptr_t)&eglQuerySurface_soloader },
    { "eglSwapBuffers", (uintptr_t)&eglSwapBuffers },
    { "eglTerminate", (uintptr_t)&eglTerminate_soloader },

    {"abort", (uintptr_t)&abort},
    {"exit", (uintptr_t)&exit},

    {"fopen", (uintptr_t)&fopen},
    {"fclose", (uintptr_t)&fclose},
    {"fdopen", (uintptr_t)&fdopen},
    {"fflush", (uintptr_t)&fflush},
    {"fgetc", (uintptr_t)&fgetc},
    {"fgets", (uintptr_t)&fgets},
    {"fputs", (uintptr_t)&fputs},
    {"fputc", (uintptr_t)&fputc},
    {"fprintf", (uintptr_t)&fprintf},
    {"fread", (uintptr_t)&fread},
    {"fseek", (uintptr_t)&fseek},
    {"ftell", (uintptr_t)&ftell},
    {"fwrite", (uintptr_t)&fwrite},
    {"fstat", (uintptr_t)&fstat},
    {"ferror", (uintptr_t)&ferror},
    {"feof", (uintptr_t)&feof},
    {"setvbuf", (uintptr_t)&setvbuf},

    {"getenv", (uintptr_t)&getenv},

    { "glActiveTexture", (uintptr_t)&glActiveTexture_soloader },
    { "glAlphaFunc", (uintptr_t)&glAlphaFunc_soloader },
    { "glAlphaFuncx", (uintptr_t)&glAlphaFuncx_soloader },
    { "glBindBuffer", (uintptr_t)&glBindBuffer_soloader },
    { "glBindTexture", (uintptr_t)&glBindTexture_soloader },
    { "glBlendFunc", (uintptr_t)&glBlendFunc_soloader },
    { "glBufferData", (uintptr_t)&glBufferData_soloader },
    { "glBufferSubData", (uintptr_t)&glBufferSubData_soloader },
    { "glClear", (uintptr_t)&glClear_soloader },
    { "glClearColor", (uintptr_t)&glClearColor_soloader },
    { "glClearColorx", (uintptr_t)&glClearColorx_soloader },
    { "glClearDepthf", (uintptr_t)&glClearDepthf_soloader },
    { "glClearDepthx", (uintptr_t)&glClearDepthx_soloader },
    { "glClearStencil", (uintptr_t)&glClearStencil_soloader },
    { "glClientActiveTexture", (uintptr_t)&glClientActiveTexture_soloader },
    { "glClipPlanef", (uintptr_t)&glClipPlanef_soloader },
    { "glClipPlanex", (uintptr_t)&glClipPlanex_soloader },
    { "glColor4f", (uintptr_t)&glColor4f_soloader },
    { "glColor4ub", (uintptr_t)&glColor4ub_soloader },
    { "glColor4x", (uintptr_t)&glColor4x_soloader },
    { "glColorMask", (uintptr_t)&glColorMask_soloader },
    { "glColorPointer", (uintptr_t)&glColorPointer_soloader },
    { "glCompressedTexImage2D", (uintptr_t)&glCompressedTexImage2D_soloader },
    { "glCompressedTexSubImage2D", (uintptr_t)&glCompressedTexSubImage2D_soloader },
    { "glCopyTexImage2D", (uintptr_t)&glCopyTexImage2D_soloader },
    { "glCopyTexSubImage2D", (uintptr_t)&glCopyTexSubImage2D_soloader },
    { "glCullFace", (uintptr_t)&glCullFace_soloader },
    { "glDeleteBuffers", (uintptr_t)&glDeleteBuffers_soloader },
    { "glDeleteTextures", (uintptr_t)&glDeleteTextures_soloader },
    { "glDepthFunc", (uintptr_t)&glDepthFunc_soloader },
    { "glDepthMask", (uintptr_t)&glDepthMask_soloader },
    { "glDepthRangef", (uintptr_t)&glDepthRangef_soloader },
    { "glDepthRangex", (uintptr_t)&glDepthRangex_soloader },
    { "glDisable", (uintptr_t)&glDisable_soloader },
    { "glDisableClientState", (uintptr_t)&glDisableClientState_soloader },
    { "glDrawArrays", (uintptr_t)&glDrawArrays_soloader },
    { "glDrawElements", (uintptr_t)&glDrawElements_soloader },
    { "glEnable", (uintptr_t)&glEnable_soloader },
    { "glEnableClientState", (uintptr_t)&glEnableClientState_soloader },
    { "glFinish", (uintptr_t)&glFinish_soloader },
    { "glFlush", (uintptr_t)&glFlush_soloader },
    { "glFogf", (uintptr_t)&glFogf_soloader },
    { "glFogfv", (uintptr_t)&glFogfv_soloader },
    { "glFogx", (uintptr_t)&glFogx_soloader },
    { "glFogxv", (uintptr_t)&glFogxv_soloader },
    { "glFrontFace", (uintptr_t)&glFrontFace_soloader },
    { "glFrustumf", (uintptr_t)&glFrustumf_soloader },
    { "glFrustumx", (uintptr_t)&glFrustumx_soloader },
    { "glGenBuffers", (uintptr_t)&glGenBuffers_soloader },
    { "glGenTextures", (uintptr_t)&glGenTextures_soloader },
    { "glGetBooleanv", (uintptr_t)&glGetBooleanv_soloader },
    { "glGetBufferParameteriv", (uintptr_t)&glGetBufferParameteriv_soloader },
    { "glGetClipPlanef", (uintptr_t)&glGetClipPlanef_soloader },
    { "glGetClipPlanex", (uintptr_t)&glGetClipPlanex_soloader },
    { "glGetError", (uintptr_t)&glGetError_soloader },
    { "glGetFixedv", (uintptr_t)&glGetFixedv_soloader },
    { "glGetFloatv", (uintptr_t)&glGetFloatv_soloader },
    { "glGetIntegerv", (uintptr_t)&glGetIntegerv_soloader },
    { "glGetLightfv", (uintptr_t)&glGetLightfv_soloader },
    { "glGetLightxv", (uintptr_t)&glGetLightxv_soloader },
    { "glGetMaterialfv", (uintptr_t)&glGetMaterialfv_soloader },
    { "glGetMaterialxv", (uintptr_t)&glGetMaterialxv_soloader },
    { "glGetPointerv", (uintptr_t)&glGetPointerv_soloader },
    { "glGetString", (uintptr_t)&glGetString_soloader },
    { "glGetTexEnvfv", (uintptr_t)&glGetTexEnvfv_soloader },
    { "glGetTexEnviv", (uintptr_t)&glGetTexEnviv_soloader },
    { "glGetTexEnvxv", (uintptr_t)&glGetTexEnvxv_soloader },
    { "glGetTexParameterfv", (uintptr_t)&glGetTexParameterfv_soloader },
    { "glGetTexParameteriv", (uintptr_t)&glGetTexParameteriv_soloader },
    { "glGetTexParameterxv", (uintptr_t)&glGetTexParameterxv_soloader },
    { "glHint", (uintptr_t)&glHint_soloader },
    { "glIsBuffer", (uintptr_t)&glIsBuffer_soloader },
    { "glIsEnabled", (uintptr_t)&glIsEnabled_soloader },
    { "glIsTexture", (uintptr_t)&glIsTexture_soloader },
    { "glLightModelf", (uintptr_t)&glLightModelf_soloader },
    { "glLightModelfv", (uintptr_t)&glLightModelfv_soloader },
    { "glLightModelx", (uintptr_t)&glLightModelx_soloader },
    { "glLightModelxv", (uintptr_t)&glLightModelxv_soloader },
    { "glLightf", (uintptr_t)&glLightf_soloader },
    { "glLightfv", (uintptr_t)&glLightfv_soloader },
    { "glLightx", (uintptr_t)&glLightx_soloader },
    { "glLightxv", (uintptr_t)&glLightxv_soloader },
    { "glLineWidth", (uintptr_t)&glLineWidth_soloader },
    { "glLineWidthx", (uintptr_t)&glLineWidthx_soloader },
    { "glLoadIdentity", (uintptr_t)&glLoadIdentity_soloader },
    { "glLoadMatrixf", (uintptr_t)&glLoadMatrixf_soloader },
    { "glLoadMatrixx", (uintptr_t)&glLoadMatrixx_soloader },
    { "glLogicOp", (uintptr_t)&glLogicOp_soloader },
    { "glMaterialf", (uintptr_t)&glMaterialf_soloader },
    { "glMaterialfv", (uintptr_t)&glMaterialfv_soloader },
    { "glMaterialx", (uintptr_t)&glMaterialx_soloader },
    { "glMaterialxv", (uintptr_t)&glMaterialxv_soloader },
    { "glMatrixMode", (uintptr_t)&glMatrixMode_soloader },
    { "glMultMatrixf", (uintptr_t)&glMultMatrixf_soloader },
    { "glMultMatrixx", (uintptr_t)&glMultMatrixx_soloader },
    { "glMultiTexCoord4f", (uintptr_t)&glMultiTexCoord4f_soloader },
    { "glMultiTexCoord4x", (uintptr_t)&glMultiTexCoord4x_soloader },
    { "glNormal3f", (uintptr_t)&glNormal3f_soloader },
    { "glNormal3x", (uintptr_t)&glNormal3x_soloader },
    { "glNormalPointer", (uintptr_t)&glNormalPointer_soloader },
    { "glOrthof", (uintptr_t)&glOrthof_soloader },
    { "glOrthox", (uintptr_t)&glOrthox_soloader },
    { "glPixelStorei", (uintptr_t)&glPixelStorei_soloader },
    { "glPointParameterf", (uintptr_t)&glPointParameterf_soloader },
    { "glPointParameterfv", (uintptr_t)&glPointParameterfv_soloader },
    { "glPointParameterx", (uintptr_t)&glPointParameterx_soloader },
    { "glPointParameterxv", (uintptr_t)&glPointParameterxv_soloader },
    { "glPointSize", (uintptr_t)&glPointSize_soloader },
    { "glPointSizex", (uintptr_t)&glPointSizex_soloader },
    { "glPolygonOffset", (uintptr_t)&glPolygonOffset_soloader },
    { "glPolygonOffsetx", (uintptr_t)&glPolygonOffsetx_soloader },
    { "glPopMatrix", (uintptr_t)&glPopMatrix_soloader },
    { "glPushMatrix", (uintptr_t)&glPushMatrix_soloader },
    { "glReadPixels", (uintptr_t)&glReadPixels_soloader },
    { "glRotatef", (uintptr_t)&glRotatef_soloader },
    { "glRotatex", (uintptr_t)&glRotatex_soloader },
    { "glSampleCoverage", (uintptr_t)&glSampleCoverage_soloader },
    { "glSampleCoveragex", (uintptr_t)&glSampleCoveragex_soloader },
    { "glScalef", (uintptr_t)&glScalef_soloader },
    { "glScalex", (uintptr_t)&glScalex_soloader },
    { "glScissor", (uintptr_t)&glScissor_soloader },
    { "glShadeModel", (uintptr_t)&glShadeModel_soloader },
    { "glStencilFunc", (uintptr_t)&glStencilFunc_soloader },
    { "glStencilMask", (uintptr_t)&glStencilMask_soloader },
    { "glStencilOp", (uintptr_t)&glStencilOp_soloader },
    { "glTexCoordPointer", (uintptr_t)&glTexCoordPointer_soloader },
    { "glTexEnvf", (uintptr_t)&glTexEnvf_soloader },
    { "glTexEnvfv", (uintptr_t)&glTexEnvfv_soloader },
    { "glTexEnvi", (uintptr_t)&glTexEnvi_soloader },
    { "glTexEnviv", (uintptr_t)&glTexEnviv_soloader },
    { "glTexEnvx", (uintptr_t)&glTexEnvx_soloader },
    { "glTexEnvxv", (uintptr_t)&glTexEnvxv_soloader },
    { "glTexImage2D", (uintptr_t)&glTexImage2D_soloader },
    { "glTexParameterf", (uintptr_t)&glTexParameterf_soloader },
    { "glTexParameterfv", (uintptr_t)&glTexParameterfv_soloader },
    { "glTexParameteri", (uintptr_t)&glTexParameteri_soloader },
    { "glTexParameteriv", (uintptr_t)&glTexParameteriv_soloader },
    { "glTexParameterx", (uintptr_t)&glTexParameterx_soloader },
    { "glTexParameterxv", (uintptr_t)&glTexParameterxv_soloader },
    { "glTexSubImage2D", (uintptr_t)&glTexSubImage2D_soloader },
    { "glTranslatef", (uintptr_t)&glTranslatef_soloader },
    { "glTranslatex", (uintptr_t)&glTranslatex_soloader },
    { "glVertexPointer", (uintptr_t)&glVertexPointer_soloader },
    { "glViewport", (uintptr_t)&glViewport_soloader },
    
    // this only uses setjmp in the JPEG loader but not longjmp
    // probably doesn't matter if they're compatible or not
    {"setjmp", (uintptr_t)&setjmp},

    {"memcmp", (uintptr_t)&memcmp},
    {"wmemcmp", (uintptr_t)&wmemcmp},
    {"memcpy", (uintptr_t)&memcpy},
    {"memmove", (uintptr_t)&memmove},
    {"memset", (uintptr_t)&memset},
    {"memchr", (uintptr_t)&memchr},

    {"printf", (uintptr_t)&debugPrintf},

    {"bsearch", (uintptr_t)&bsearch},
    {"qsort", (uintptr_t)&qsort},

    {"snprintf", (uintptr_t)&snprintf},
    {"sprintf", (uintptr_t)&sprintf},
    {"vsnprintf", (uintptr_t)&vsnprintf},
    {"vsprintf", (uintptr_t)&vsprintf},

    {"sscanf", (uintptr_t)&sscanf},

    {"close", (uintptr_t)&close},
    {"lseek", (uintptr_t)&lseek},
    {"mkdir", (uintptr_t)&mkdir},
    {"open", (uintptr_t)&open},
    {"read", (uintptr_t)&read},
    {"stat", (uintptr_t)stat},
    {"write", (uintptr_t)&write},

    {"strcasecmp", (uintptr_t)&strcasecmp},
    {"strcat", (uintptr_t)&strcat},
    {"strchr", (uintptr_t)&strchr},
    {"strcmp", (uintptr_t)&strcmp},
    {"strcoll", (uintptr_t)&strcoll},
    {"strcpy", (uintptr_t)&strcpy},
    {"stpcpy", (uintptr_t)&stpcpy},
    {"strerror", (uintptr_t)&strerror},
    {"strlen", (uintptr_t)&strlen_wrap},
    {"strncasecmp", (uintptr_t)&strncasecmp},
    {"strncat", (uintptr_t)&strncat},
    {"strncmp", (uintptr_t)&strncmp},
    {"strncpy", (uintptr_t)&strncpy},
    {"strpbrk", (uintptr_t)&strpbrk},
    {"strrchr", (uintptr_t)&strrchr},
    {"strstr", (uintptr_t)&strstr},
    {"strtod", (uintptr_t)&strtod},
    {"strtok", (uintptr_t)&strtok},
    {"strtol", (uintptr_t)&strtol},
    {"strtoul", (uintptr_t)&strtoul},
    {"strtof", (uintptr_t)&strtof},
    {"strxfrm", (uintptr_t)&strxfrm},

    {"srand", (uintptr_t)&srand},
    {"rand", (uintptr_t)&rand},

    {"nanosleep", (uintptr_t)&nanosleep},
    {"usleep", (uintptr_t)&usleep},

    {"wctob", (uintptr_t)&wctob},
    {"wctype", (uintptr_t)&wctype},
    {"wcsxfrm", (uintptr_t)&wcsxfrm},
    {"iswctype", (uintptr_t)&iswctype},
    {"wcscoll", (uintptr_t)&wcscoll},
    {"wcsftime", (uintptr_t)&wcsftime},
    {"mbrtowc", (uintptr_t)&mbrtowc},
    {"wcrtomb", (uintptr_t)&wcrtomb},
    {"wcslen", (uintptr_t)&wcslen},
    {"btowc", (uintptr_t)&btowc},
    {"__cxa_finalize", (uintptr_t)&__cxa_finalize},
    {"__strlen_chk", (uintptr_t)&__strlen_chk},
    {"puts", (uintptr_t)&puts},
    {"__vsprintf_chk", (uintptr_t)&__vsprintf_chk},
    {"clearerr", (uintptr_t)&clearerr},
    {"perror", (uintptr_t)&perror},
    {"__strcpy_chk", (uintptr_t)&__strcpy_chk},
    {"__strcat_chk", (uintptr_t)&__strcat_chk},
    {"unlink", (uintptr_t)&unlink},
    {"fileno", (uintptr_t)&fileno},
    {"__strncpy_chk2", (uintptr_t)&__strncpy_chk2},
    {"exp2", (uintptr_t)&exp2},
    {"atan", (uintptr_t)&atan},
    {"sincos", (uintptr_t)&sincos_soloader},
    {"getc", (uintptr_t)&getc},
    {"fscanf", (uintptr_t)&fscanf},
    {"sincosf", (uintptr_t)&sincosf_soloader},
    {"expf", (uintptr_t)&expf},
    {"longjmp", (uintptr_t)&longjmp},
    {"ldiv", (uintptr_t)&ldiv},
    {"atan2", (uintptr_t)&atan2},
    {"__vsnprintf_chk", (uintptr_t)&__vsnprintf_chk},
    {"__memcpy_chk", (uintptr_t)&__memcpy_chk},
    {"gmtime", (uintptr_t)&gmtime},
    {"fseeko", (uintptr_t)&fseeko},
    {"ftello", (uintptr_t)&ftello},
    {"closedir", (uintptr_t)&closedir},
    {"opendir", (uintptr_t)&opendir},
    {"readdir", (uintptr_t)&readdir},
    {"rewind", (uintptr_t)&rewind},
    {"remove", (uintptr_t)&remove},
    {"wcstombs", (uintptr_t)&wcstombs},
    {"mbstowcs", (uintptr_t)&mbstowcs},
    {"wmemcpy", (uintptr_t)&wmemcpy},
    {"wmemmove", (uintptr_t)&wmemmove},
    {"wmemset", (uintptr_t)&wmemset},
    {"modff", (uintptr_t)&modff},
    {"__strncpy_chk", (uintptr_t)&__strncpy_chk2},
    
    {"pipe", (uintptr_t)&pipe},
    {"newlocale", (uintptr_t)&newlocale},
    {"uselocale", (uintptr_t)&uselocale},
    {"vsscanf", (uintptr_t)&vsscanf},
    {"vasprintf", (uintptr_t)&vasprintf},
    {"isxdigit", (uintptr_t)&isxdigit},
    {"mbsrtowcs", (uintptr_t)&mbsrtowcs},
    {"setlocale", (uintptr_t)&setlocale},
    {"freelocale", (uintptr_t)&freelocale},
    {"iswlower", (uintptr_t)&iswlower},
    {"islower", (uintptr_t)&islower},
    {"isupper", (uintptr_t)&isupper},
    {"iswspace", (uintptr_t)&iswspace},
    {"iswprint", (uintptr_t)&iswprint},
    {"iswblank", (uintptr_t)&iswblank},
    {"iswcntrl", (uintptr_t)&iswcntrl},
    {"iswupper", (uintptr_t)&iswupper},
    {"iswalpha", (uintptr_t)&iswalpha},
    {"iswdigit", (uintptr_t)&iswdigit},
    {"iswpunct", (uintptr_t)&iswpunct},
    {"iswxdigit", (uintptr_t)&iswxdigit},
    {"wcsnrtombs", (uintptr_t)&wcsnrtombs},
    {"mbsnrtowcs", (uintptr_t)&mbsnrtowcs},
    {"mbtowc", (uintptr_t)&mbtowc},
    {"__ctype_get_mb_cur_max", (uintptr_t)&__ctype_get_mb_cur_max},
    {"mbrlen", (uintptr_t)&mbrlen},
    {"localeconv", (uintptr_t)&localeconv},
    //{"strtoll_l", (uintptr_t)&strtoll_l},
    //{"strtoull_l", (uintptr_t)&strtoull_l},
    //{"strtold_l", (uintptr_t)&strtold_l},
    {"posix_memalign", (uintptr_t)&posix_memalign},
    {"__open_2", (uintptr_t)&open},
    {"__read_chk", (uintptr_t)&read},
    {"wmemchr", (uintptr_t)&wmemchr},
    {"wcstol", (uintptr_t)&wcstol},
    {"wcstoul", (uintptr_t)&wcstoul},
    {"strtoll", (uintptr_t)&strtoll},
    {"wcstoll", (uintptr_t)&wcstoll},
    {"strtoull", (uintptr_t)&strtoull},
    {"wcstoull", (uintptr_t)&wcstoull},
    {"wcstof", (uintptr_t)&wcstof},
    {"wcstod", (uintptr_t)&wcstod},
    {"strtold", (uintptr_t)&strtold},
    {"wcstold", (uintptr_t)&wcstold},
    {"swprintf", (uintptr_t)&swprintf},
    {"strerror_r", (uintptr_t)&strerror_r},
    {"sysconf", (uintptr_t)&sysconf},
    {"syscall", (uintptr_t)&syscall},
    {"vfprintf", (uintptr_t)&vfprintf},
    //{"android_set_abort_message", (uintptr_t)&android_set_abort_message},
    //{"openlog", (uintptr_t)&openlog},
    //{"syslog", (uintptr_t)&syslog},
    //{"closelog", (uintptr_t)&closelog},
    {"__memmove_chk", (uintptr_t)&__memmove_chk_soloader},
};

size_t dynlib_numfunctions =
    sizeof(dynlib_functions) / sizeof(*dynlib_functions);

void update_imports(void) {
  // Initialize ctype for glibc compatibility
  __ctype_ = (char *)__ctype_b_loc();
}
