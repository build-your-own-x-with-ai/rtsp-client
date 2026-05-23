#ifndef PACKET_LOGGER_H
#define PACKET_LOGGER_H

#include <stdint.h>
#include <stddef.h>

// 初始化数据包日志系统
void packet_logger_init(const char* log_file);

// 初始化二进制捕获
void packet_logger_init_capture(const char* capture_file);

// 记录 RTSP 请求/响应
void packet_logger_rtsp_request(const char* method, const char* url, const char* headers);
void packet_logger_rtsp_response(int status_code, const char* status_text, const char* headers, const char* body);

// 捕获 RTSP 消息到二进制文件
void packet_logger_capture_rtsp(const uint8_t* data, size_t size, int is_request);

// 记录 RTP 数据包
void packet_logger_rtp_packet(const uint8_t* data, size_t size, int stream_index);

// 记录原始数据（十六进制转储）
void packet_logger_hex_dump(const char* label, const uint8_t* data, size_t size);

// 记录统计信息
void packet_logger_stats(int packets_received, int packets_lost, int bytes_received);

// 关闭日志系统
void packet_logger_close(void);

#endif
