# Packet Logging Example

## 启用数据包日志

使用 `--log` 参数启用详细的数据包分析日志：

```bash
./build/rtsp_client --tcp --log packets.log rtsp://127.0.0.1:8554/stream
```

## 日志内容示例

日志文件包含类似 Wireshark 和 StreamEye Studio Analyzer 的详细信息：

### RTP 数据包分析

```
[2026-05-23 14:30:15] === RTP PACKET #1 (Stream 0) ===
  Size: 1412 bytes
  Version: 2
  Padding: 0
  Extension: 0
  CSRC Count: 0
  Marker: 0
  Payload Type: 96
  Sequence: 12345
  Timestamp: 90000
  SSRC: 0x12345678
  Payload Size: 1400 bytes
  Hex Dump (first 64 bytes):
    0000: 80 60 30 39 00 01 5f 90 12 34 56 78 67 42 00 1e  .`09.._..4VxgB..
    0010: 96 54 0e 0f fe 00 02 68 ce 3c 80 00 00 01 67 42  .T.....h.<....gB
    0020: 00 1e 96 54 0e 0f fe 00 02 68 ce 3c 80 00 00 01  ...T.....h.<....
    0030: 68 ce 38 cb 00 00 03 00 01 00 00 03 00 32 0f 16  h.8..........2..
    ... (1348 more bytes)
```

### 十六进制转储格式

每行显示：
- **偏移量**: 数据在包中的位置
- **十六进制**: 16 字节的十六进制表示
- **ASCII**: 可打印字符（不可打印字符显示为 `.`）

### 会话统计

```
[2026-05-23 14:30:45] === STATISTICS ===
  Packets Received: 220
  Packets Lost: 0
  Bytes Received: 310480
  Total Logged Packets: 220
  Total Logged Bytes: 310480
```

## 日志文件结构

```
=================================================
RTSP Client Packet Analyzer Log
=================================================
Session started: Fri May 23 14:30:10 2026

[timestamp] === RTP PACKET #1 ===
  [packet details]
  [hex dump]

[timestamp] === RTP PACKET #2 ===
  [packet details]
  [hex dump]

...

[timestamp] === STATISTICS ===
  [session statistics]

[timestamp] === SESSION END ===
Total packets logged: 220
Total bytes logged: 310480
```

## 分析工具

日志文件可以用于：
- 调试 RTSP/RTP 协议问题
- 分析网络传输性能
- 检查数据包丢失和乱序
- 验证 H.264 NAL 单元结构
- 比对客户端和服务器的数据包

## 与其他工具对比

| 功能 | RTSP Client Logger | Wireshark | StreamEye |
|------|-------------------|-----------|-----------|
| RTP 头部解析 | ✓ | ✓ | ✓ |
| 十六进制转储 | ✓ | ✓ | ✓ |
| ASCII 显示 | ✓ | ✓ | ✓ |
| 时间戳 | ✓ | ✓ | ✓ |
| 统计信息 | ✓ | ✓ | ✓ |
| 实时捕获 | - | ✓ | ✓ |
| 图形界面 | - | ✓ | ✓ |
| 文本日志 | ✓ | - | - |
