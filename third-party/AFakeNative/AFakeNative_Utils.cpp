#include "AFakeNative_Utils.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

uint64_t AFN_timeMillis() {
    struct timeval te{};
    gettimeofday(&te, nullptr);
    long long milliseconds = te.tv_sec*1000LL + te.tv_usec/1000;
    return milliseconds;
}

void LOG_ALWAYS_FATAL_IF(bool cond, const char * fmt, ...) {
    if (cond) {
        static char text[2048];
        static char fmt_2[2048];
        snprintf(fmt_2, 2047, "FATAL: %s\n", fmt);

        va_list list;
        va_start(list, fmt);
        vsnprintf(text, 2048, fmt_2, list);
        va_end(list);

        printf(text);
        abort();
    }
}

void LOG_ALWAYS_FATAL(const char * fmt, ...) {
    static char text[2048];
    static char fmt_2[2048];
    snprintf(fmt_2, 2047, "FATAL: %s\n", fmt);

    va_list list;
    va_start(list, fmt);
    vsnprintf(text, 2048, fmt_2, list);
    va_end(list);

    printf(text);
    abort();
}

void ALOGE(const char * fmt, ...) {
    static char text[2048];
    static char fmt_2[2048];
    snprintf(fmt_2, 2047, "ALOGE: %s\n", fmt);

    va_list list;
    va_start(list, fmt);
    vsnprintf(text, 2048, fmt_2, list);
    va_end(list);

    printf(text);
}

void ALOGW(const char * fmt, ...) {
    static char text[2048];
    static char fmt_2[2048];
    snprintf(fmt_2, 2047, "ALOGW: %s\n", fmt);

    va_list list;
    va_start(list, fmt);
    vsnprintf(text, 2048, fmt_2, list);
    va_end(list);

    printf(text);
}

void ALOGD(const char * fmt, ...) {
    static char text[2048];
    static char fmt_2[2048];
    snprintf(fmt_2, 2047, "ALOGD: %s\n", fmt);

    va_list list;
    va_start(list, fmt);
    vsnprintf(text, 2048, fmt_2, list);
    va_end(list);

    printf(text);
}