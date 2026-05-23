CC = gcc
CFLAGS = -Wall -Wextra -std=c11 $(shell pkg-config --cflags libavformat libavcodec libavutil libswscale sdl2)
LDFLAGS = $(shell pkg-config --libs libavformat libavcodec libavutil libswscale sdl2) -lm

SRC_DIR = src
BUILD_DIR = build
TARGET = $(BUILD_DIR)/rtsp_client

SOURCES = $(SRC_DIR)/main.c $(SRC_DIR)/rtsp_client.c $(SRC_DIR)/decoder.c $(SRC_DIR)/renderer.c $(SRC_DIR)/utils.c $(SRC_DIR)/packet_logger.c $(SRC_DIR)/rtsp_interceptor.c
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean
