CXX        := /usr/bin/g++
CXXFLAGS   := -std=c++17 -Wall -Wextra -O2 -Ilib
LDFLAGS    := -lncurses
DEBUGFLAGS := -DDEBUG=1
BUILD_DIR  := build
TARGET     := s5h
SRC := main.cpp $(wildcard lib/*.cpp)
OBJ := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(notdir $(SRC)))

.PHONY: all debug clean run run-debug

all: $(TARGET)

debug: CXXFLAGS += $(DEBUGFLAGS)
debug: clean $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ) $(LDFLAGS)

$(BUILD_DIR)/%.o: %.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: lib/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

run: all
	./$(TARGET)

run-debug: debug
	./$(TARGET)