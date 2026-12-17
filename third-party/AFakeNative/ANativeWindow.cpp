#include <cstdlib>
#include <cstring>
#include <cstdio>
#include "ANativeWindow.h"

#include <SDL3/SDL.h>
extern SDL_Window* sdl_window;

typedef struct nativeWindow {
    int dummy;

} nativeWindow;

ANativeWindow * ANativeWindow_create() {
    nativeWindow win;

    auto ret = (ANativeWindow *) malloc(sizeof(nativeWindow));
    memcpy(ret, &win, sizeof(nativeWindow));

    return ret;
}

int32_t ANativeWindow_getWidth(ANativeWindow* window) {
    int w;
    SDL_GetWindowSizeInPixels(sdl_window, &w, NULL);
    return w;
}

int32_t ANativeWindow_getHeight(ANativeWindow* window) {
    int h;
    SDL_GetWindowSizeInPixels(sdl_window, NULL, &h);
    return h;
}

int32_t ANativeWindow_getFormat(ANativeWindow* window) {
    return 1; // AHARDWAREBUFFER_FORMAT_R8G8B8A8_UNORM
}

int32_t ANativeWindow_setBuffersGeometry(ANativeWindow* window,
                                         int32_t width, int32_t height, int32_t format) {
    SDL_SetWindowSize(sdl_window, width, height);
    return 0;
}
