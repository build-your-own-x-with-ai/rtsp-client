#ifndef RTSP_INTERCEPTOR_H
#define RTSP_INTERCEPTOR_H

#include <libavformat/avformat.h>

// 启用 RTSP 协议拦截
void rtsp_interceptor_enable(void);

// 禁用 RTSP 协议拦截
void rtsp_interceptor_disable(void);

// 设置 AVFormatContext 使用拦截器
int rtsp_interceptor_setup(AVFormatContext* fmt_ctx);

#endif
