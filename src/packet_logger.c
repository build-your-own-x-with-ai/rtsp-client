#include "packet_logger.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

static FILE* log_file = NULL;
static FILE* capture_file = NULL;
static int packet_count = 0;
static int total_bytes = 0;

void packet_logger_init(const char* filename) {
    if (filename) {
        log_file = fopen(filename, "w");
        if (!log_file) {
            log_error("Failed to open packet log file: %s", filename);
            return;
        }

        // 写入文件头
        fprintf(log_file, "=================================================\n");
        fprintf(log_file, "RTSP Client Packet Analyzer Log\n");
        fprintf(log_file, "=================================================\n");

        time_t now = time(NULL);
        fprintf(log_file, "Session started: %s\n", ctime(&now));
        fflush(log_file);

        log_info("Packet logging enabled: %s", filename);
    }
}

void packet_logger_init_capture(const char* filename) {
    if (filename) {
        capture_file = fopen(filename, "wb");
        if (!capture_file) {
            log_error("Failed to open capture file: %s", filename);
            return;
        }

        // 写入文件头（魔数）
        const char magic[8] = "RTSPCA\x01\x00";  // RTSP Capture v1.0
        fwrite(magic, 1, 8, capture_file);
        fflush(capture_file);

        log_info("Binary capture enabled: %s", filename);
    }
}

static void write_timestamp(void) {
    if (!log_file) return;

    time_t now = time(NULL);
    struct tm* tm_info = localtime(&now);
    char timestamp[64];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm_info);
    fprintf(log_file, "\n[%s] ", timestamp);
}

void packet_logger_rtsp_request(const char* method, const char* url, const char* headers) {
    if (!log_file) return;

    write_timestamp();
    fprintf(log_file, ">>> RTSP REQUEST >>>\n");
    fprintf(log_file, "%s %s RTSP/1.0\n", method, url);
    if (headers) {
        fprintf(log_file, "%s", headers);
    }
    fprintf(log_file, "\n");
    fflush(log_file);
}

void packet_logger_capture_rtsp(const uint8_t* data, size_t size, int is_request) {
    if (!capture_file || !data || size == 0) return;

    struct timeval tv;
    gettimeofday(&tv, NULL);
    uint64_t timestamp_us = tv.tv_sec * 1000000ULL + tv.tv_usec;
    uint32_t packet_size = (uint32_t)size;
    uint8_t packet_type = 0;  // RTSP
    uint8_t direction = is_request ? 0 : 1;  // 0=TX(发送), 1=RX(接收)
    uint16_t reserved = 0;

    fwrite(&timestamp_us, sizeof(uint64_t), 1, capture_file);
    fwrite(&packet_size, sizeof(uint32_t), 1, capture_file);
    fwrite(&packet_type, sizeof(uint8_t), 1, capture_file);
    fwrite(&direction, sizeof(uint8_t), 1, capture_file);
    fwrite(&reserved, sizeof(uint16_t), 1, capture_file);
    fwrite(data, 1, size, capture_file);
    fflush(capture_file);
}

void packet_logger_rtsp_response(int status_code, const char* status_text,
                                  const char* headers, const char* body) {
    if (!log_file) return;

    write_timestamp();
    fprintf(log_file, "<<< RTSP RESPONSE <<<\n");
    fprintf(log_file, "RTSP/1.0 %d %s\n", status_code, status_text ? status_text : "");
    if (headers) {
        fprintf(log_file, "%s", headers);
    }
    if (body) {
        fprintf(log_file, "\n%s", body);
    }
    fprintf(log_file, "\n");
    fflush(log_file);
}

void packet_logger_rtp_packet(const uint8_t* data, size_t size, int stream_index) {
    if (!data || size < 12) return;

    // 写入二进制捕获
    if (capture_file) {
        struct timeval tv;
        gettimeofday(&tv, NULL);
        uint64_t timestamp_us = tv.tv_sec * 1000000ULL + tv.tv_usec;
        uint32_t packet_size = (uint32_t)size;
        uint8_t packet_type = 1;  // RTP
        uint8_t direction = 1;    // RX (接收)
        uint16_t reserved = 0;

        fwrite(&timestamp_us, sizeof(uint64_t), 1, capture_file);
        fwrite(&packet_size, sizeof(uint32_t), 1, capture_file);
        fwrite(&packet_type, sizeof(uint8_t), 1, capture_file);
        fwrite(&direction, sizeof(uint8_t), 1, capture_file);
        fwrite(&reserved, sizeof(uint16_t), 1, capture_file);
        fwrite(data, 1, size, capture_file);
        fflush(capture_file);
    }

    if (!log_file) return;

    packet_count++;
    total_bytes += size;

    // 解析 RTP 头部
    uint8_t version = (data[0] >> 6) & 0x03;
    uint8_t padding = (data[0] >> 5) & 0x01;
    uint8_t extension = (data[0] >> 4) & 0x01;
    uint8_t csrc_count = data[0] & 0x0F;
    uint8_t marker = (data[1] >> 7) & 0x01;
    uint8_t payload_type = data[1] & 0x7F;
    uint16_t sequence = (data[2] << 8) | data[3];
    uint32_t timestamp = (data[4] << 24) | (data[5] << 16) | (data[6] << 8) | data[7];
    uint32_t ssrc = (data[8] << 24) | (data[9] << 16) | (data[10] << 8) | data[11];

    write_timestamp();
    fprintf(log_file, "=== RTP PACKET #%d (Stream %d) ===\n", packet_count, stream_index);
    fprintf(log_file, "  Size: %zu bytes\n", size);
    fprintf(log_file, "  Version: %d\n", version);
    fprintf(log_file, "  Padding: %d\n", padding);
    fprintf(log_file, "  Extension: %d\n", extension);
    fprintf(log_file, "  CSRC Count: %d\n", csrc_count);
    fprintf(log_file, "  Marker: %d\n", marker);
    fprintf(log_file, "  Payload Type: %d\n", payload_type);
    fprintf(log_file, "  Sequence: %u\n", sequence);
    fprintf(log_file, "  Timestamp: %u\n", timestamp);
    fprintf(log_file, "  SSRC: 0x%08X\n", ssrc);
    fprintf(log_file, "  Payload Size: %zu bytes\n", size - 12);

    // 显示前 64 字节的十六进制数据
    size_t dump_size = size < 64 ? size : 64;
    fprintf(log_file, "  Hex Dump (first %zu bytes):\n", dump_size);
    for (size_t i = 0; i < dump_size; i += 16) {
        fprintf(log_file, "    %04zx: ", i);

        // 十六进制
        for (size_t j = 0; j < 16 && i + j < dump_size; j++) {
            fprintf(log_file, "%02x ", data[i + j]);
        }

        // 填充空格
        for (size_t j = dump_size - i; j < 16; j++) {
            fprintf(log_file, "   ");
        }

        fprintf(log_file, " | ");

        // ASCII
        for (size_t j = 0; j < 16 && i + j < dump_size; j++) {
            uint8_t c = data[i + j];
            fprintf(log_file, "%c", (c >= 32 && c <= 126) ? c : '.');
        }

        fprintf(log_file, "\n");
    }

    if (size > 64) {
        fprintf(log_file, "    ... (%zu more bytes)\n", size - 64);
    }

    fprintf(log_file, "\n");
    fflush(log_file);
}

void packet_logger_hex_dump(const char* label, const uint8_t* data, size_t size) {
    if (!log_file || !data) return;

    write_timestamp();
    fprintf(log_file, "=== HEX DUMP: %s ===\n", label ? label : "Data");
    fprintf(log_file, "  Size: %zu bytes\n", size);

    for (size_t i = 0; i < size; i += 16) {
        fprintf(log_file, "  %04zx: ", i);

        // 十六进制
        for (size_t j = 0; j < 16 && i + j < size; j++) {
            fprintf(log_file, "%02x ", data[i + j]);
        }

        // 填充空格
        for (size_t j = size - i; j < 16 && j < 16; j++) {
            fprintf(log_file, "   ");
        }

        fprintf(log_file, " | ");

        // ASCII
        for (size_t j = 0; j < 16 && i + j < size; j++) {
            uint8_t c = data[i + j];
            fprintf(log_file, "%c", (c >= 32 && c <= 126) ? c : '.');
        }

        fprintf(log_file, "\n");
    }

    fprintf(log_file, "\n");
    fflush(log_file);
}

void packet_logger_stats(int packets_received, int packets_lost, int bytes_received) {
    if (!log_file) return;

    write_timestamp();
    fprintf(log_file, "=== STATISTICS ===\n");
    fprintf(log_file, "  Packets Received: %d\n", packets_received);
    fprintf(log_file, "  Packets Lost: %d\n", packets_lost);
    fprintf(log_file, "  Bytes Received: %d\n", bytes_received);
    fprintf(log_file, "  Total Logged Packets: %d\n", packet_count);
    fprintf(log_file, "  Total Logged Bytes: %d\n", total_bytes);
    fprintf(log_file, "\n");
    fflush(log_file);
}

void packet_logger_close(void) {
    if (log_file) {
        write_timestamp();
        fprintf(log_file, "=== SESSION END ===\n");
        fprintf(log_file, "Total packets logged: %d\n", packet_count);
        fprintf(log_file, "Total bytes logged: %d\n", total_bytes);
        fprintf(log_file, "\n");

        fclose(log_file);
        log_file = NULL;

        log_info("Packet logging closed. Total: %d packets, %d bytes",
                 packet_count, total_bytes);
    }

    if (capture_file) {
        fclose(capture_file);
        capture_file = NULL;
        log_info("Binary capture closed");
    }
}
