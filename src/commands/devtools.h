#pragma once

#include <dpp/dpp.h>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <mutex>
#include "../globals.h"
#include "../utils/base64.h"
#include "../utils/sha256.h"
#include "../utils/url_codec.h"
#include "../utils/json_fmt.h"

// ── Dev Tools command handlers ───────────────────────────────────────────

namespace cmd_devtools {

inline void handle(dpp::cluster& bot, const dpp::slashcommand_t& event, const std::string& cmd) {

    if (cmd == "code") {
        std::string lang = std::get<std::string>(event.get_parameter("language"));
        std::string code = std::get<std::string>(event.get_parameter("code"));

        // Convert \n literals to actual newlines
        std::string processed;
        for (size_t i = 0; i < code.size(); i++) {
            if (i + 1 < code.size() && code[i] == '\\' && code[i+1] == 'n') {
                processed += '\n';
                i++;
            } else {
                processed += code[i];
            }
        }

        std::string msg = "```" + lang + "\n" + processed + "\n```";
        if (msg.size() > 2000) {
            event.reply("Code is too long! Max ~1950 characters.");
            return;
        }
        event.reply(msg);
    }

    else if (cmd == "base64") {
        std::string action = std::get<std::string>(event.get_parameter("action"));
        std::string text = std::get<std::string>(event.get_parameter("text"));

        if (action == "encode") {
            event.reply("**Base64 Encoded:**\n```\n" + base64::encode(text) + "\n```");
        } else {
            std::string decoded = base64::decode(text);
            if (decoded.empty() && !text.empty()) {
                event.reply("Failed to decode. Make sure the input is valid Base64.");
            } else {
                event.reply("**Base64 Decoded:**\n```\n" + decoded + "\n```");
            }
        }
    }

    else if (cmd == "hash") {
        std::string text = std::get<std::string>(event.get_parameter("text"));

        dpp::embed embed = dpp::embed()
            .set_title("SHA-256 Hash")
            .set_color(0x2c3e50)
            .add_field("Input", "`" + text + "`", false)
            .add_field("SHA-256", "`" + sha256_impl::hash(text) + "`", false);

        event.reply(dpp::message(event.command.channel_id, embed));
    }

    else if (cmd == "timestamp") {
        std::string input = std::get<std::string>(event.get_parameter("unix"));

        time_t ts;
        if (input == "now") {
            ts = time(nullptr);
        } else {
            try {
                ts = static_cast<time_t>(std::stoll(input));
            } catch (...) {
                event.reply("Invalid timestamp. Use a number or `now`.");
                return;
            }
        }

        char buf[64];
        struct tm tm_buf;
        gmtime_r(&ts, &tm_buf);
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S UTC", &tm_buf);

        dpp::embed embed = dpp::embed()
            .set_title("Timestamp Converter")
            .set_color(0x1abc9c)
            .add_field("Unix", "`" + std::to_string(ts) + "`", true)
            .add_field("UTC", "`" + std::string(buf) + "`", true)
            .add_field("Discord Format", "<t:" + std::to_string(ts) + ":F>", false)
            .add_field("Relative", "<t:" + std::to_string(ts) + ":R>", false);

        event.reply(dpp::message(event.command.channel_id, embed));
    }

    else if (cmd == "color") {
        std::string hex = std::get<std::string>(event.get_parameter("hex"));
        if (!hex.empty() && hex[0] == '#') hex = hex.substr(1);

        uint32_t color_val;
        try {
            color_val = static_cast<uint32_t>(std::stoul(hex, nullptr, 16));
        } catch (...) {
            event.reply("Invalid hex color. Use format like `ff5733` or `#ff5733`.");
            return;
        }

        int r = (color_val >> 16) & 0xFF;
        int g = (color_val >> 8) & 0xFF;
        int b = color_val & 0xFF;

        // RGB to HSL
        double rd = r / 255.0, gd = g / 255.0, bd = b / 255.0;
        double max_c = std::max({rd, gd, bd}), min_c = std::min({rd, gd, bd});
        double l = (max_c + min_c) / 2.0;
        double h = 0, s = 0;
        if (max_c != min_c) {
            double d = max_c - min_c;
            s = l > 0.5 ? d / (2.0 - max_c - min_c) : d / (max_c + min_c);
            if (max_c == rd) h = (gd - bd) / d + (gd < bd ? 6 : 0);
            else if (max_c == gd) h = (bd - rd) / d + 2;
            else h = (rd - gd) / d + 4;
            h /= 6.0;
        }

        std::ostringstream hex_fmt;
        hex_fmt << "#" << std::hex << std::uppercase << std::setfill('0') << std::setw(6) << color_val;

        dpp::embed embed = dpp::embed()
            .set_title("Color Preview")
            .set_color(color_val)
            .add_field("Hex", hex_fmt.str(), true)
            .add_field("RGB", std::to_string(r) + ", " + std::to_string(g) + ", " + std::to_string(b), true)
            .add_field("HSL", std::to_string(static_cast<int>(h * 360)) + "\xC2\xB0, " +
                              std::to_string(static_cast<int>(s * 100)) + "%, " +
                              std::to_string(static_cast<int>(l * 100)) + "%", true)
            .set_description("The embed color shows the preview of this color.");

        event.reply(dpp::message(event.command.channel_id, embed));
    }

    else if (cmd == "urlencode") {
        std::string action = std::get<std::string>(event.get_parameter("action"));
        std::string text = std::get<std::string>(event.get_parameter("text"));

        if (action == "encode") {
            event.reply("**URL Encoded:**\n```\n" + url_codec::encode(text) + "\n```");
        } else {
            event.reply("**URL Decoded:**\n```\n" + url_codec::decode(text) + "\n```");
        }
    }

    else if (cmd == "json") {
        std::string input = std::get<std::string>(event.get_parameter("input"));
        std::string formatted = format_json(input);

        if (formatted.size() > 1900) {
            event.reply("Formatted JSON is too long to display (>" + std::to_string(formatted.size()) + " chars).");
            return;
        }

        event.reply("```json\n" + formatted + "\n```");
    }

    else if (cmd == "timer") {
        int64_t minutes = 25;  // default Pomodoro
        if (event.get_parameter("minutes").index() != 0) {
            minutes = std::get<int64_t>(event.get_parameter("minutes"));
        }
        if (minutes < 1 || minutes > 180) {
            event.reply("Timer must be between 1 and 180 minutes.");
            return;
        }

        dpp::snowflake user_id = event.command.usr.id;
        dpp::snowflake channel_id = event.command.channel_id;

        dpp::embed embed = dpp::embed()
            .set_title("Pomodoro Timer Started")
            .set_color(0xe74c3c)
            .set_description("Focus time: **" + std::to_string(minutes) + " minutes**\n\n"
                "Stay focused! I'll notify you when time is up.")
            .set_footer(dpp::embed_footer().set_text("Started by " + event.command.usr.format_username()))
            .set_timestamp(time(nullptr));

        event.reply(dpp::message(event.command.channel_id, embed));

        bot.start_timer([&bot, user_id, channel_id, minutes](const dpp::timer& timer) {
            dpp::embed done_embed = dpp::embed()
                .set_title("Pomodoro Timer Done!")
                .set_color(0x2ecc71)
                .set_description("Your **" + std::to_string(minutes) + " minute** focus session is complete!\n"
                    "Time for a break!");
            dpp::message msg(channel_id, done_embed);
            msg.set_content("<@" + std::to_string(user_id) + ">");
            bot.message_create(msg);
            bot.stop_timer(timer);
        }, static_cast<uint64_t>(minutes * 60));
    }

    else if (cmd == "snippet") {
        std::string action = std::get<std::string>(event.get_parameter("action"));
        dpp::snowflake guild_id = event.command.guild_id;

        if (action == "save") {
            if (event.get_parameter("name").index() == 0 || event.get_parameter("code").index() == 0) {
                event.reply("Usage: `/snippet save name:<name> code:<your code>`");
                return;
            }
            std::string name = std::get<std::string>(event.get_parameter("name"));
            std::string code = std::get<std::string>(event.get_parameter("code"));

            {
                std::lock_guard<std::mutex> lock(snippets_mutex);
                snippets[guild_id][name] = code;
            }
            event.reply("Snippet `" + name + "` saved!");
        }
        else if (action == "get") {
            if (event.get_parameter("name").index() == 0) {
                event.reply("Usage: `/snippet get name:<name>`");
                return;
            }
            std::string name = std::get<std::string>(event.get_parameter("name"));
            std::lock_guard<std::mutex> lock(snippets_mutex);
            auto guild_it = snippets.find(guild_id);
            if (guild_it == snippets.end() || guild_it->second.find(name) == guild_it->second.end()) {
                event.reply("Snippet `" + name + "` not found.");
                return;
            }
            event.reply("**Snippet: " + name + "**\n```\n" + guild_it->second[name] + "\n```");
        }
        else if (action == "list") {
            std::lock_guard<std::mutex> lock(snippets_mutex);
            auto guild_it = snippets.find(guild_id);
            if (guild_it == snippets.end() || guild_it->second.empty()) {
                event.reply("No snippets saved in this server.");
                return;
            }
            std::string list = "**Saved Snippets:**\n";
            for (auto& [name, _] : guild_it->second) {
                list += "- `" + name + "`\n";
            }
            event.reply(list);
        }
        else if (action == "delete") {
            if (event.get_parameter("name").index() == 0) {
                event.reply("Usage: `/snippet delete name:<name>`");
                return;
            }
            std::string name = std::get<std::string>(event.get_parameter("name"));
            std::lock_guard<std::mutex> lock(snippets_mutex);
            auto guild_it = snippets.find(guild_id);
            if (guild_it == snippets.end() || guild_it->second.erase(name) == 0) {
                event.reply("Snippet `" + name + "` not found.");
                return;
            }
            event.reply("Snippet `" + name + "` deleted.");
        }
    }
}

} // namespace cmd_devtools
