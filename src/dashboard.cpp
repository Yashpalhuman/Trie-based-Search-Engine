#include "dashboard.h"
#include <fstream>
#include <string>

size_t get_current_memory_kb() {

// if you have linux
#ifdef __linux__
    std::ifstream file("/proc/self/status");
    std::string line;
    while (std::getline(file, line)) {
        if (line.rfind("VmHWM:", 0) == 0) {
            // e.g. "VmHWM:   12345 kB"
            auto pos = line.find_first_of("0123456789");
            if (pos != std::string::npos) {
                size_t kb = std::stoul(line.substr(pos));
                return kb;
            }
        }
    }
#endif
    return 0; // unsupported platform
}
