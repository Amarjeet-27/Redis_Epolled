CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pthread -Iinclude

SRC_DIR = src
BUILD_DIR = build

SOURCES = \
	$(SRC_DIR)/main.cpp \
	$(SRC_DIR)/server.cpp \
	$(SRC_DIR)/resp_parser.cpp \
	$(SRC_DIR)/event_loop.cpp \
	$(SRC_DIR)/net_utils.cpp \
	$(SRC_DIR)/connection.cpp \
	$(SRC_DIR)/datastore.cpp \

TARGET = $(BUILD_DIR)/redis_v2

all: $(TARGET)
$(TARGET): $(SOURCES)
	mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean