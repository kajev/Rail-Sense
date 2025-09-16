# RailSense - Real-Time Railway Data Acquisition System

**A multithreaded C++ application demonstrating embedded systems engineering skills for railway sensor monitoring.**

[![Build Status](https://img.shields.io/badge/build-passing-brightgreen.svg)]()
[![C++17](https://img.shields.io/badge/C++-17-blue.svg)]()
[![License](https://img.shields.io/badge/license-MIT-blue.svg)]()
[![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux-lightgrey.svg)]()

## Overview

RailSense is a real-time data acquisition system designed specifically for railway sensor monitoring. Built with modern C++ and emphasizing embedded systems principles, it demonstrates multithreading, socket programming, and cross-platform development skills relevant to transportation systems engineering.

### Key Features

- **Real-Time Data Collection**: 10Hz sensor sampling with precise timing constraints
- **Multithreaded Architecture**: Producer-consumer pattern with thread-safe operations
- **Cross-Platform Compatibility**: Runs on Windows and Linux using STL and platform APIs
- **Network Communication**: TCP server for real-time data streaming
- **Railway-Specific Simulation**: Temperature, motion, and GPS sensors relevant to rail systems
- **Structured Logging**: CSV output with millisecond-precision timestamps
- **Statistical Analysis**: Real-time computation of sensor trends and correlations

## Technical Specifications

### System Architecture
```
┌─────────────────┐    ┌──────────────────┐    ┌─────────────────┐
│ SensorGenerator │───▶│   DataProcessor  │───▶│  NetworkSender  │
│  (10Hz Sampling)│    │  (Real-time      │    │ (TCP Server     │
│                 │    │   Analysis)      │    │  Port 8080)     │
└─────────────────┘    └──────────────────┘    └─────────────────┘
         │                        │                        │
         ▼                        ▼                        ▼
┌─────────────────┐    ┌──────────────────┐    ┌─────────────────┐
│     Logger      │    │   Thread Pool    │    │   Statistics    │
│ (CSV + Console) │    │                  │    │   Dashboard     │
└─────────────────┘    └──────────────────┘    └─────────────────┘
```

### Threading Model
- **Thread 1**: Data collection at 10Hz sampling rate
- **Thread 2**: Real-time data processing and analysis
- **Thread 3**: Network communication and client management
- **Main Thread**: System coordination and lifecycle management

### Performance Characteristics
- **Sampling Rate**: 10Hz (100ms intervals)
- **Analysis Window**: 100 samples (rolling 10-second window)
- **Network Updates**: 1Hz JSON streaming
- **Memory Usage**: Bounded buffers prevent memory growth
- **Latency**: Sub-millisecond processing pipeline

## Quick Start

### Prerequisites
- C++17 compatible compiler (GCC 7+ or MSVC 2017+)
- CMake 3.10+ (optional)
- pthread library support

### Building

**Linux/macOS:**
```bash
git clone https://github.com/yourusername/railsense.git
cd railsense
make
```

**Windows (MinGW):**
```bash
git clone https://github.com/yourusername/railsense.git
cd railsense
g++ -std=c++17 -pthread -o rt_data_system.exe main.cpp -lws2_32
```

**Windows (Visual Studio):**
```bash
cl /std:c++17 /EHsc main.cpp ws2_32.lib /Fe:rt_data_system.exe
```

### Running

```bash
./rt_data_system        # Linux/macOS
rt_data_system.exe      # Windows
```

### Network Interface

Connect to the TCP server for real-time data:
```bash
telnet localhost 8080   # or nc localhost 8080
```

Expected JSON output:
```json
{
  "avg_temp": 24.50,
  "min_temp": 18.20,
  "max_temp": 31.40,
  "avg_motion": 1.20,
  "max_motion": 2.10,
  "avg_speed": 67.30,
  "samples": 150
}
```

## Core Technologies Demonstrated

### C++ and STL
- **Modern C++17 features**: Smart pointers, range-based loops, chrono library
- **STL Containers**: vector, queue, mutex, atomic for efficient data structures
- **STL Algorithms**: accumulate, min_element, max_element for statistical processing
- **Memory Management**: RAII principles and bounded buffer implementations

### Multithreading
- **std::thread**: Concurrent execution of data collection, processing, and networking
- **std::mutex & std::lock_guard**: Thread-safe data access and protection
- **std::condition_variable**: Efficient producer-consumer synchronization
- **std::atomic**: Lock-free operations for system state management

### Socket Programming
- **Cross-platform sockets**: Windows WinSock and Linux BSD sockets
- **TCP server implementation**: Non-blocking connection handling
- **JSON data transmission**: Structured real-time data streaming
- **Client management**: Multiple client support with connection lifecycle

### Embedded Systems Concepts
- **Real-time constraints**: Deterministic 10Hz sampling with timing guarantees
- **Bounded memory usage**: Rolling windows prevent unlimited growth
- **Resource cleanup**: Automatic resource management with RAII
- **Error recovery**: Graceful handling of sensor and network failures

## Project Structure

```
railsense/
├── main.cpp                # Complete system implementation
├── Makefile               # Cross-platform build system
├── README.md              # This file
├── sensor_data.csv        # Generated sensor log (after running)
└── LICENSE                # MIT license
```

## Output Files

### sensor_data.csv
Comma-separated values with columns:
- Timestamp (YYYY-MM-DD HH:MM:SS.mmm)
- Temperature (Celsius)
- Motion X, Y, Z (g-force)
- GPS Latitude, Longitude (decimal degrees)
- GPS Speed (km/h)

### Console Output
Real-time system status including:
- Thread lifecycle events
- Statistical analysis summaries
- Network connection status
- Error reporting and recovery

## Development Decisions

### Single-File Architecture
The monolithic design reflects embedded systems practices where:
- **Resource constraints** favor simple, self-contained applications
- **Deployment simplicity** reduces integration complexity
- **Code review efficiency** enables complete system understanding
- **Academic presentation** facilitates demonstration and explanation

### Railway Domain Focus
Sensor simulation targets transportation applications:
- **Temperature monitoring** for equipment thermal management
- **Motion detection** for vibration analysis and safety systems
- **GPS tracking** for fleet management and scheduling
- **Speed monitoring** for regulatory compliance

### Cross-Platform Design
Platform abstraction demonstrates:
- **Professional development practices** for diverse deployment environments
- **Code maintainability** across Windows and Linux systems
- **Embedded systems versatility** for various hardware platforms

## Future Enhancements

- **CAN bus interface**: Integration with automotive/railway communication protocols
- **Safety-critical features**: SIL certification compliance for railway applications
- **Hardware abstraction layer**: Support for actual sensor hardware
- **Real-time scheduling**: Integration with RTOS concepts
- **Advanced analytics**: Machine learning for predictive maintenance

## Educational Value

This project demonstrates competencies essential for embedded software engineering:

### Technical Skills
- Modern C++ programming with industry best practices
- Multithreaded application architecture and synchronization
- Network programming with robust error handling
- Cross-platform development and build systems
- Real-time systems design and performance optimization

### Engineering Practices
- Structured problem decomposition and modular design
- Documentation and code organization for team collaboration
- Version control integration and professional project management
- Requirements analysis and system specification
- Testing strategies and quality assurance

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add some amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## Contact

**Project Purpose**: Demonstrates embedded systems engineering skills for transportation industry positions.

**Technical Focus**: Real-time data acquisition, multithreading, and cross-platform C++ development.

---

*This project showcases practical embedded software engineering competencies relevant to railway systems development and real-time data processing applications.*