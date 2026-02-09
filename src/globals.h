#pragma once

#include <dpp/dpp.h>
#include <chrono>
#include <map>
#include <mutex>
#include <string>

// ── Globals ──────────────────────────────────────────────────────────────

inline auto bot_start_time = std::chrono::steady_clock::now();

// In-memory snippet storage: guild_id -> { name -> code }
inline std::map<dpp::snowflake, std::map<std::string, std::string>> snippets;
inline std::mutex snippets_mutex;
