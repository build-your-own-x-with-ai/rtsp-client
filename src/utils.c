#include "utils.h"
#include <stdio.h>
#include <stdarg.h>
#include <time.h>
#include <libavutil/error.h>

static void log_with_timestamp(const char* level, const char* format, va_list args) {
    time_t now = time(NULL);
    struct tm* tm_info = localtime(&now);
    char time_buf[64];
    strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", tm_info);

    printf("[%s] [%s] ", time_buf, level);
    vprintf(format, args);
    printf("\n");
}

void log_info(const char* format, ...) {
    va_list args;
    va_start(args, format);
    log_with_timestamp("INFO", format, args);
    va_end(args);
}

void log_error(const char* format, ...) {
    va_list args;
    va_start(args, format);
    log_with_timestamp("ERROR", format, args);
    va_end(args);
}

void log_debug(const char* format, ...) {
    va_list args;
    va_start(args, format);
    log_with_timestamp("DEBUG", format, args);
    va_end(args);
}

void log_av_error(const char* prefix, int errnum) {
    char errbuf[AV_ERROR_MAX_STRING_SIZE];
    av_strerror(errnum, errbuf, sizeof(errbuf));
    log_error("%s: %s", prefix, errbuf);
}
