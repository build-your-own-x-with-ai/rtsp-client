#include "rtsp_interceptor.h"
#include "packet_logger.h"
#include "utils.h"
#include <libavutil/log.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

static int interceptor_enabled = 0;

// 自定义日志回调，捕获 RTSP 协议消息
static void rtsp_log_callback(void* ptr, int level, const char* fmt, va_list vl) {
    // 先调用默认日志输出
    va_list vl_copy;
    va_copy(vl_copy, vl);
    av_log_default_callback(ptr, level, fmt, vl_copy);
    va_end(vl_copy);

    // 然后检查是否需要捕获
    if (interceptor_enabled && fmt) {
        char line[2048];
        int len = vsnprintf(line, sizeof(line) - 1, fmt, vl);
        if (len > 0 && len < (int)sizeof(line) - 1) {
            line[len] = '\0';

            // 检查是否是 RTSP 协议消息
            if (strstr(line, "RTSP/1.0")) {
                // 判断是请求还是响应
                int is_request = 0;
                if (strstr(line, "OPTIONS") || strstr(line, "DESCRIBE") ||
                    strstr(line, "SETUP") || strstr(line, "PLAY") ||
                    strstr(line, "TEARDOWN") || strstr(line, "PAUSE")) {
                    is_request = 1;
                }

                // 捕获到二进制文件
                packet_logger_capture_rtsp((const uint8_t*)line, strlen(line), is_request);
            }
        }
    }
}

void rtsp_interceptor_enable(void) {
    if (!interceptor_enabled) {
        // 设置自定义日志回调
        av_log_set_callback(rtsp_log_callback);

        // 设置日志级别为 debug 以捕获 RTSP 消息
        av_log_set_level(AV_LOG_DEBUG);

        interceptor_enabled = 1;
        log_info("RTSP interceptor enabled");
    }
}

void rtsp_interceptor_disable(void) {
    if (interceptor_enabled) {
        // 恢复默认日志回调
        av_log_set_callback(av_log_default_callback);

        interceptor_enabled = 0;
        log_info("RTSP interceptor disabled");
    }
}

int rtsp_interceptor_setup(AVFormatContext* fmt_ctx) {
    (void)fmt_ctx;  // 不需要使用
    return 0;
}

