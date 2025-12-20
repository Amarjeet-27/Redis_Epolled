CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pthread -Iinclude

SRC_DIR = src
BUILD_DIR = build

SOURCES = \
	$(SRC_DIR)/main.cpp \
	$(SRC_DIR)/server.cpp \
	$(SRC_DIR)/client_handler.cpp \
	$(SRC_DIR)/resp_parser.cpp \
	$(SRC_DIR)/datastore.cpp \
	$(SRC_DIR)/command_parser.cpp

TARGET = $(BUILD_DIR)/redis_v2

all: $(TARGET)
$(TARGET): $(SOURCES)
	mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean