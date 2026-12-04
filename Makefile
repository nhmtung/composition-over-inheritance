CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra

BUILD_DIR := build

EX1_DIR  := src/Example1_FileSystem
EX1_SRCS := $(EX1_DIR)/main.cpp $(EX1_DIR)/fs.cpp
EX1_BIN  := $(BUILD_DIR)/ex1_filesystem.exe

EX2_DIR  := src/Example2_Employee
EX2_INC  := -I$(EX2_DIR)/include
EX2_SRCS := $(EX2_DIR)/src/main.cpp \
            $(EX2_DIR)/src/company.cpp \
            $(EX2_DIR)/src/employee.cpp \
            $(EX2_DIR)/src/engineer.cpp \
            $(EX2_DIR)/src/manager.cpp
EX2_BIN  := $(BUILD_DIR)/ex2_employee.exe

.PHONY: all ex1 ex2 run run-ex1 run-ex2 clean

all: ex1 ex2

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

ex1: $(EX1_BIN)

$(EX1_BIN): $(EX1_SRCS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(EX1_SRCS) -o $(EX1_BIN)

ex2: $(EX2_BIN)

$(EX2_BIN): $(EX2_SRCS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(EX2_INC) $(EX2_SRCS) -o $(EX2_BIN)

run-ex1: ex1
	./$(EX1_BIN)

run-ex2: ex2
	./$(EX2_BIN)

run: run-ex1 run-ex2

clean:
	rm -rf $(BUILD_DIR)
