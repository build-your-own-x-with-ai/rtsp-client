#ifndef UTILS_H
#define UTILS_H

#include <libavutil/error.h>

void log_info(const char* format, ...);
void log_error(const char* format, ...);
void log_debug(const char* format, ...);
void log_av_error(const char* prefix, int errnum);

#endif
