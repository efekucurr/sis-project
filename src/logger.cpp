#include "logger.hpp"

#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>

namespace {

std::string timestamp() {
    const std::time_t now = std::time(nullptr);
    std::tm local{};
    localtime_r(&now, &local);
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &local);
    return buffer;
}

void write(const char* level, const std::string& message) {
    const std::string line = timestamp() + " [" + level + "] " + message;
    const char* path = std::getenv("LOG_FILE");
    if (path != nullptr && *path != '\0') {
        std::ofstream out(path, std::ios::app);
        if (out) {
            out << line << '\n';
            return;
        }
    }
    std::cerr << line << '\n';
}

}  // namespace

namespace logger {

void info(const std::string& message) { write("INFO", message); }

void error(const std::string& message) { write("ERROR", message); }

}  // namespace logger
