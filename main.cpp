#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <chrono>
#include <random>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <atomic>
#include <algorithm>
#include <numeric>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #define SOCKET int
    #define INVALID_SOCKET -1
    #define SOCKET_ERROR -1
    #define closesocket close
#endif

// Sensor data structure
struct SensorData {
    std::chrono::system_clock::time_point timestamp;
    double temperature;
    double motion_x;
    double motion_y;  
    double motion_z;
    double gps_lat;
    double gps_lon;
    double gps_speed;
    
    SensorData() : timestamp(std::chrono::system_clock::now()),
                   temperature(0), motion_x(0), motion_y(0), motion_z(0),
                   gps_lat(0), gps_lon(0), gps_speed(0) {}
};

// Thread-safe logger class
class Logger {
private:
    std::mutex log_mutex;
    std::ofstream log_file;
    
public:
    Logger(const std::string& filename) : log_file(filename) {
        if (!log_file.is_open()) {
            throw std::runtime_error("Failed to open log file: " + filename);
        }
        
        log_file << "Timestamp,Temperature(C),MotionX(g),MotionY(g),MotionZ(g),"
                    "GPS_Lat,GPS_Lon,GPS_Speed(kmh)\n";
    }
    
    ~Logger() {
        if (log_file.is_open()) {
            log_file.close();
        }
    }
    
    void log_sensor_data(const SensorData& data) {
        std::lock_guard<std::mutex> lock(log_mutex);
        
        auto time_t = std::chrono::system_clock::to_time_t(data.timestamp);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            data.timestamp.time_since_epoch()) % 1000;
        
        log_file << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S")
                 << "." << std::setfill('0') << std::setw(3) << ms.count()
                 << "," << std::fixed << std::setprecision(2)
                 << data.temperature << "," << data.motion_x << "," << data.motion_y 
                 << "," << data.motion_z << "," << std::setprecision(6)
                 << data.gps_lat << "," << data.gps_lon << "," << std::setprecision(2)
                 << data.gps_speed << "\n";
        log_file.flush();
    }
    
    void log_message(const std::string& message) {
        std::lock_guard<std::mutex> lock(log_mutex);
        std::cout << "[" << std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count() 
                  << "] " << message << std::endl;
    }
};

// Simulated sensor data generator
class SensorDataGenerator {
private:
    std::random_device rd;
    std::mt19937 gen;
    std::normal_distribution<double> temp_dist;
    std::normal_distribution<double> motion_dist;
    std::uniform_real_distribution<double> gps_lat_dist;
    std::uniform_real_distribution<double> gps_lon_dist;
    std::uniform_real_distribution<double> speed_dist;
    
    double base_lat = 35.6762; // Tokyo latitude
    double base_lon = 139.6503; // Tokyo longitude
    
public:
    SensorDataGenerator() : gen(rd()), 
                           temp_dist(25.0, 5.0),
                           motion_dist(0.0, 0.5),
                           gps_lat_dist(-0.01, 0.01),
                           gps_lon_dist(-0.01, 0.01),
                           speed_dist(0.0, 120.0) {}
    
    SensorData generate_sample() {
        SensorData data;
        data.timestamp = std::chrono::system_clock::now();
        data.temperature = temp_dist(gen);
        data.motion_x = motion_dist(gen);
        data.motion_y = motion_dist(gen);
        data.motion_z = 1.0 + motion_dist(gen); // 1g baseline + noise
        data.gps_lat = base_lat + gps_lat_dist(gen);
        data.gps_lon = base_lon + gps_lon_dist(gen);
        data.gps_speed = speed_dist(gen);
        
        return data;
    }
};

// Real-time data processor and analyzer
class DataProcessor {
private:
    std::vector<SensorData> data_buffer;
    std::mutex buffer_mutex;
    size_t max_buffer_size;
    
public:
    DataProcessor(size_t buffer_size = 100) : max_buffer_size(buffer_size) {
        data_buffer.reserve(buffer_size);
    }
    
    void add_data(const SensorData& data) {
        std::lock_guard<std::mutex> lock(buffer_mutex);
        
        data_buffer.push_back(data);
        
        // Maintain rolling window
        if (data_buffer.size() > max_buffer_size) {
            data_buffer.erase(data_buffer.begin());
        }
    }
    
    struct AnalysisResult {
        double avg_temperature;
        double min_temperature;
        double max_temperature;
        double avg_motion_magnitude;
        double max_motion_magnitude;
        double avg_speed;
        size_t sample_count;
        
        AnalysisResult() : avg_temperature(0), min_temperature(0), max_temperature(0),
                          avg_motion_magnitude(0), max_motion_magnitude(0),
                          avg_speed(0), sample_count(0) {}
    };
    
    AnalysisResult analyze_data() {
        std::lock_guard<std::mutex> lock(buffer_mutex);
        AnalysisResult result;
        
        if (data_buffer.empty()) {
            return result;
        }
        
        result.sample_count = data_buffer.size();
        
        std::vector<double> temps;
        std::vector<double> motion_mags;
        std::vector<double> speeds;
        
        for (const auto& data : data_buffer) {
            temps.push_back(data.temperature);
            speeds.push_back(data.gps_speed);
            
            // Calculate motion magnitude
            double motion_mag = std::sqrt(data.motion_x * data.motion_x + 
                                        data.motion_y * data.motion_y + 
                                        data.motion_z * data.motion_z);
            motion_mags.push_back(motion_mag);
        }
        
        // Calculate statistics
        result.avg_temperature = std::accumulate(temps.begin(), temps.end(), 0.0) / temps.size();
        result.min_temperature = *std::min_element(temps.begin(), temps.end());
        result.max_temperature = *std::max_element(temps.begin(), temps.end());
        
        result.avg_motion_magnitude = std::accumulate(motion_mags.begin(), motion_mags.end(), 0.0) / motion_mags.size();
        result.max_motion_magnitude = *std::max_element(motion_mags.begin(), motion_mags.end());
        
        result.avg_speed = std::accumulate(speeds.begin(), speeds.end(), 0.0) / speeds.size();
        
        return result;
    }
};

// Network communication class
class NetworkSender {
private:
    SOCKET server_socket;
    bool is_initialized;
    
public:
    NetworkSender() : server_socket(INVALID_SOCKET), is_initialized(false) {
#ifdef _WIN32
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            throw std::runtime_error("WSAStartup failed");
        }
#endif
        is_initialized = true;
    }
    
    ~NetworkSender() {
        if (server_socket != INVALID_SOCKET) {
            closesocket(server_socket);
        }
#ifdef _WIN32
        if (is_initialized) {
            WSACleanup();
        }
#endif
    }
    
    bool start_server(int port = 8080) {
        server_socket = socket(AF_INET, SOCK_STREAM, 0);
        if (server_socket == INVALID_SOCKET) {
            return false;
        }
        
        int opt = 1;
        if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, 
                      (const char*)&opt, sizeof(opt)) < 0) {
            return false;
        }
        
        sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        server_addr.sin_port = htons(port);
        
        if (bind(server_socket, (sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
            return false;
        }
        
        if (listen(server_socket, 5) == SOCKET_ERROR) {
            return false;
        }
        
        return true;
    }
    
    void send_analysis_data(const DataProcessor::AnalysisResult& result) {
        // Simple JSON format for demonstration
        std::stringstream ss;
        ss << "{"
           << "\"avg_temp\":" << std::fixed << std::setprecision(2) << result.avg_temperature << ","
           << "\"min_temp\":" << result.min_temperature << ","
           << "\"max_temp\":" << result.max_temperature << ","
           << "\"avg_motion\":" << result.avg_motion_magnitude << ","
           << "\"max_motion\":" << result.max_motion_magnitude << ","
           << "\"avg_speed\":" << result.avg_speed << ","
           << "\"samples\":" << result.sample_count
           << "}\n";
           
        std::string json_data = ss.str();
        
        // Non-blocking check for client connections
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(server_socket, &readfds);
        
        timeval timeout;
        timeout.tv_sec = 0;
        timeout.tv_usec = 0;
        
        if (select(server_socket + 1, &readfds, nullptr, nullptr, &timeout) > 0) {
            sockaddr_in client_addr;
            socklen_t client_len = sizeof(client_addr);
            SOCKET client_socket = accept(server_socket, (sockaddr*)&client_addr, &client_len);
            
            if (client_socket != INVALID_SOCKET) {
                send(client_socket, json_data.c_str(), json_data.length(), 0);
                closesocket(client_socket);
            }
        }
    }
};

// Main system coordinator
class RealTimeDataSystem {
private:
    std::unique_ptr<Logger> logger;
    std::unique_ptr<SensorDataGenerator> sensor_gen;
    std::unique_ptr<DataProcessor> processor;
    std::unique_ptr<NetworkSender> network;
    
    std::atomic<bool> running;
    std::thread data_collection_thread;
    std::thread data_processing_thread;
    std::thread network_thread;
    
    std::queue<SensorData> data_queue;
    std::mutex queue_mutex;
    std::condition_variable queue_cv;
    
public:
    RealTimeDataSystem() : running(false) {
        logger = std::make_unique<Logger>("sensor_data.csv");
        sensor_gen = std::make_unique<SensorDataGenerator>();
        processor = std::make_unique<DataProcessor>();
        network = std::make_unique<NetworkSender>();
    }
    
    ~RealTimeDataSystem() {
        stop();
    }
    
    bool start() {
        if (running.load()) {
            return false;
        }
        
        logger->log_message("Starting Real-Time Data Acquisition System...");
        
        if (!network->start_server(8080)) {
            logger->log_message("Warning: Failed to start network server on port 8080");
        } else {
            logger->log_message("Network server started on localhost:8080");
        }
        
        running.store(true);
        
        // Start worker threads
        data_collection_thread = std::thread(&RealTimeDataSystem::data_collection_worker, this);
        data_processing_thread = std::thread(&RealTimeDataSystem::data_processing_worker, this);
        network_thread = std::thread(&RealTimeDataSystem::network_worker, this);
        
        logger->log_message("All threads started successfully");
        return true;
    }
    
    void stop() {
        if (!running.load()) {
            return;
        }
        
        logger->log_message("Stopping Real-Time Data Acquisition System...");
        running.store(false);
        queue_cv.notify_all();
        
        // Join all threads
        if (data_collection_thread.joinable()) {
            data_collection_thread.join();
        }
        if (data_processing_thread.joinable()) {
            data_processing_thread.join();
        }
        if (network_thread.joinable()) {
            network_thread.join();
        }
        
        logger->log_message("System stopped successfully");
    }
    
    void run_for_duration(int seconds) {
        if (!start()) {
            std::cerr << "Failed to start system" << std::endl;
            return;
        }
        
        std::this_thread::sleep_for(std::chrono::seconds(seconds));
        stop();
    }
    
private:
    // Data collection worker thread
    void data_collection_worker() {
        logger->log_message("Data collection thread started");
        
        while (running.load()) {
            try {
                SensorData data = sensor_gen->generate_sample();
                
                // Add to queue for processing thread
                {
                    std::lock_guard<std::mutex> lock(queue_mutex);
                    data_queue.push(data);
                }
                queue_cv.notify_one();
                
                logger->log_sensor_data(data);
                
                // Collect data at 10Hz
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
                
            } catch (const std::exception& e) {
                logger->log_message("Data collection error: " + std::string(e.what()));
            }
        }
        
        logger->log_message("Data collection thread stopped");
    }
    
    // Data processing worker thread
    void data_processing_worker() {
        logger->log_message("Data processing thread started");
        
        while (running.load()) {
            std::unique_lock<std::mutex> lock(queue_mutex);
            
            // Wait for data or stop signal
            queue_cv.wait(lock, [this] { return !data_queue.empty() || !running.load(); });
            
            while (!data_queue.empty()) {
                SensorData data = data_queue.front();
                data_queue.pop();
                lock.unlock();
                
                processor->add_data(data);
                
                lock.lock();
            }
        }
        
        logger->log_message("Data processing thread stopped");
    }
    
    // Network communication worker thread
    void network_worker() {
        logger->log_message("Network communication thread started");
        
        while (running.load()) {
            try {
                auto analysis = processor->analyze_data();
                if (analysis.sample_count > 0) {
                    network->send_analysis_data(analysis);
                    
                    // Log analysis results every 5 seconds
                    static auto last_log = std::chrono::steady_clock::now();
                    auto now = std::chrono::steady_clock::now();
                    if (std::chrono::duration_cast<std::chrono::seconds>(now - last_log).count() >= 5) {
                        std::stringstream ss;
                        ss << "Analysis: Temp(" << std::fixed << std::setprecision(1) 
                           << analysis.min_temperature << "-" << analysis.max_temperature 
                           << "°C, avg:" << analysis.avg_temperature << "°C), "
                           << "Motion(avg:" << analysis.avg_motion_magnitude << "g), "
                           << "Speed(avg:" << analysis.avg_speed << "km/h), "
                           << "Samples:" << analysis.sample_count;
                        logger->log_message(ss.str());
                        last_log = now;
                    }
                }
                
                std::this_thread::sleep_for(std::chrono::seconds(1));
                
            } catch (const std::exception& e) {
                logger->log_message("Network worker error: " + std::string(e.what()));
            }
        }
        
        logger->log_message("Network communication thread stopped");
    }
};

int main() {
    try {
        std::cout << "=== Real-Time Data Acquisition System ===" << std::endl;
        std::cout << "Embedded Systems Demo for Hitachi Rail" << std::endl;
        std::cout << "Press Ctrl+C to stop or wait 30 seconds for auto-stop" << std::endl;
        std::cout << "==========================================" << std::endl;
        
        RealTimeDataSystem system;
        
        // Run for 30 seconds demonstration
        system.run_for_duration(30);
        
        std::cout << "\nDemo completed. Check 'sensor_data.csv' for logged data." << std::endl;
        std::cout << "Connect to localhost:8080 to receive real-time analysis data." << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "System error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}