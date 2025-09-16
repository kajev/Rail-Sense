# Real-Time Data Acquisition System
# Cross-platform Makefile for Windows/Linux

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -pthread

# Detect OS
UNAME_S := $(shell uname -s 2>/dev/null || echo Windows_NT)

# Target executable
TARGET = rt_data_system

# Source files
SOURCES = main.cpp

# Windows-specific settings
ifeq ($(OS),Windows_NT)
    TARGET = rt_data_system.exe
    LDFLAGS = -lws2_32
    RM = del /Q
    MKDIR = if not exist build mkdir build
else
    # Linux/Unix settings  
    LDFLAGS = -pthread
    RM = rm -f
    MKDIR = mkdir -p build
endif

# Default target
all: $(TARGET)

# Build target
$(TARGET): $(SOURCES)
	$(MKDIR)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES) $(LDFLAGS)

# Clean build artifacts
clean:
	$(RM) $(TARGET)
	$(RM) sensor_data.csv
	$(RM) *.o

# Install dependencies (placeholder)
deps:
	@echo "No external dependencies required - using C++17 STL only"

# Run the application
run: $(TARGET)
	./$(TARGET)

# Debug build
debug: CXXFLAGS += -g -DDEBUG
debug: $(TARGET)

# Release build 
release: CXXFLAGS += -DNDEBUG
release: $(TARGET)

# Test network connectivity
test-network:
	@echo "Testing network connectivity on port 8080..."
	@echo "Run the program and then: telnet localhost 8080"
	@echo "Or use: curl http://localhost:8080"

# Show system info
info:
	@echo "System Information:"
	@echo "OS: $(UNAME_S)"
	@echo "Compiler: $(CXX)"
	@echo "Flags: $(CXXFLAGS)"
	@echo "Link Flags: $(LDFLAGS)"

.PHONY: all clean deps run debug release test-network info