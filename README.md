# RTSP Client

A simple RTSP client implementation in C using FFmpeg and SDL2 for basic video playback.

## Features

- Connect to RTSP streams (UDP/TCP transport)
- Decode video using FFmpeg (supports H.264, H.265, MPEG-4, etc.)
- Display video in real-time using SDL2
- Simple keyboard controls (ESC/Q to quit)

## Dependencies

- FFmpeg libraries: libavformat, libavcodec, libavutil, libswscale
- SDL2

### Install on Ubuntu/Debian

```bash
sudo apt-get update
sudo apt-get install libavformat-dev libavcodec-dev libavutil-dev libswscale-dev libsdl2-dev
```

## Building

### Using Make

```bash
make
```

### Using CMake

```bash
mkdir build && cd build
cmake ..
make
```

## Usage

### Basic usage (default URL)

```bash
./build/rtsp_client
```

Default URL: `rtsp://192.168.1.254/xxx.mov`

### Custom RTSP URL

```bash
./build/rtsp_client rtsp://your-camera-ip/stream
```

### Options

```bash
./build/rtsp_client [OPTIONS] [RTSP_URL]

Options:
  --tcp         Use TCP transport (default: UDP)
  --verbose     Enable verbose logging
  --help        Show help message
```

### Examples

```bash
# Use TCP transport
./build/rtsp_client --tcp rtsp://192.168.1.254/xxx.mov

# Enable verbose logging
./build/rtsp_client --verbose rtsp://192.168.1.254/xxx.mov

# Custom URL with TCP
./build/rtsp_client --tcp rtsp://admin:password@192.168.1.100:554/stream1
```

## Controls

- **ESC** or **Q**: Quit the application

## Project Structure

```
RTSP/
├── CMakeLists.txt          # CMake build configuration
├── Makefile                # Make build configuration
├── README.md               # This file
├── .gitignore
└── src/
    ├── main.c              # Application entry point
    ├── rtsp_client.c/h     # RTSP connection handling
    ├── decoder.c/h         # Video decoding
    ├── renderer.c/h        # SDL2 video rendering
    └── utils.c/h           # Logging and utilities
```

## Troubleshooting

### Connection Issues

- Verify the RTSP URL is correct and accessible
- Try using TCP transport with `--tcp` flag
- Check firewall settings
- Ensure the camera/server supports RTSP

### Build Issues

- Ensure all dependencies are installed
- Check pkg-config can find the libraries: `pkg-config --libs libavformat sdl2`

### Performance Issues

- UDP transport typically has lower latency than TCP
- Check network bandwidth and stability
- Monitor CPU usage during playback

## License

This project is provided as-is for educational purposes.
