#include "db.hpp"

#include <cstdlib>

namespace {

std::string env_or(const char* name, const std::string& fallback) {
    const char* value = std::getenv(name);
    return (value != nullptr && *value != '\0') ? std::string(value) : fallback;
}

}  // namespace

std::string connection_string_from_env() {
    return "host=" + env_or("DB_HOST", "sis-db") +
           " port=" + env_or("DB_PORT", "5432") +
           " dbname=" + env_or("POSTGRES_DB", "sis_db") +
           " user=" + env_or("POSTGRES_USER", "sis_user") +
           " password=" + env_or("POSTGRES_PASSWORD", "");
}
