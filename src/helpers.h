#pragma once

#include <dpp/dpp.h>
#include <cstdlib>
#include <random>
#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include <chrono>
#include <ctime>

// ── Helpers ──────────────────────────────────────────────────────────────

inline std::mt19937& rng() {
    static std::mt19937 gen(std::random_device{}());
    return gen;
}

inline int rand_int(int lo, int hi) {
    std::uniform_int_distribution<int> dist(lo, hi);
    return dist(rng());
}

template <typename T>
inline const T& rand_choice(const std::vector<T>& v) {
    return v[rand_int(0, static_cast<int>(v.size()) - 1)];
}

inline std::string load_token() {
    // 1) Try environment variable
    const char* env = std::getenv("DISCORD_BOT_TOKEN");
    if (env && std::string(env).size() > 0) return env;

    // 2) Try .env file in current directory
    std::ifstream f(".env");
    std::string line;
    while (std::getline(f, line)) {
        if (line.rfind("DISCORD_BOT_TOKEN=", 0) == 0) {
            auto val = line.substr(18);
            if (!val.empty()) return val;
        }
    }

    std::cerr << "ERROR: DISCORD_BOT_TOKEN not found!\n"
              << "Set it via environment variable or in a .env file.\n";
    std::exit(1);
}

inline std::string snowflake_to_date(dpp::snowflake id) {
    // Discord epoch: 2015-01-01T00:00:00Z = 1420070400 seconds
    time_t ts = static_cast<time_t>((static_cast<uint64_t>(id) >> 22) / 1000) + 1420070400;
    char buf[64];
    struct tm tm;
    gmtime_r(&ts, &tm);
    strftime(buf, sizeof(buf), "%b %d, %Y", &tm);
    return buf;
}

inline std::string format_duration(std::chrono::seconds total) {
    auto days = std::chrono::duration_cast<std::chrono::hours>(total).count() / 24;
    auto hours = std::chrono::duration_cast<std::chrono::hours>(total).count() % 24;
    auto mins = std::chrono::duration_cast<std::chrono::minutes>(total).count() % 60;
    auto secs = total.count() % 60;
    std::string result;
    if (days > 0) result += std::to_string(days) + "d ";
    if (hours > 0) result += std::to_string(hours) + "h ";
    if (mins > 0) result += std::to_string(mins) + "m ";
    result += std::to_string(secs) + "s";
    return result;
}
