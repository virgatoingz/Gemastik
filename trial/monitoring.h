#ifndef MONITORING_H
#define MONITORING_H

#include <chrono>
#include <iostream>
#include <fstream>
#include <string>
#include <unistd.h>

namespace monitoring {
    static std::chrono::high_resolution_clock::time_point _start_time, _end_time;
    static long _memory_used_kb = 0;

    inline void start_monitoring() {
        _start_time = std::chrono::high_resolution_clock::now();
    }

    inline void stop_monitoring() {
        _end_time = std::chrono::high_resolution_clock::now();

        // Baca penggunaan memori dari /proc/self/status (Linux)
        std::ifstream status_file("/proc/self/status");
        std::string line;
        while (std::getline(status_file, line)) {
            if (line.find("VmRSS:") == 0) {
                std::sscanf(line.c_str(), "VmRSS: %ld kB", &_memory_used_kb);
                break;
            }
        }
    }

    inline void print_monitoring() {
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(_end_time - _start_time).count();
        std::cout << "Execution time: " << duration << " µs\n";
        std::cout << "Memory used: " << _memory_used_kb << " KB\n";

        if (duration <= 1000000 && _memory_used_kb <= 64) {
            std::cout << "✅ Constraints met: <= 1s and <= 64KB\n";
        } else {
            std::cout << "❌ Constraints NOT met\n";
        }
    }
}

using monitoring::start_monitoring;
using monitoring::stop_monitoring;
using monitoring::print_monitoring;

#endif // MONITORING_H
