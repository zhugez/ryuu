#pragma once

#include <dpp/dpp.h>
#include <string>
#include <vector>
#include <chrono>
#include <algorithm>
#include <sstream>
#include "../globals.h"
#include "../helpers.h"

// ── Utility command handlers ─────────────────────────────────────────────

namespace cmd_utility {

inline void handle(dpp::cluster& bot, const dpp::slashcommand_t& event, const std::string& cmd) {

    if (cmd == "ping") {
        double ws_ping = bot.rest_ping * 1000.0;
        event.reply("Pong! Latency: **" + std::to_string(static_cast<int>(ws_ping)) + "ms**");
    }

    else if (cmd == "hello") {
        std::vector<std::string> greetings = {
            "Hey <@" + std::to_string(event.command.usr.id) + ">! How's it going?",
            "Hello <@" + std::to_string(event.command.usr.id) + ">! Nice to see you!",
            "Hi there <@" + std::to_string(event.command.usr.id) + ">!",
            "What's up <@" + std::to_string(event.command.usr.id) + ">!",
        };
        event.reply(rand_choice(greetings));
    }

    else if (cmd == "serverinfo") {
        dpp::guild* g = dpp::find_guild(event.command.guild_id);
        if (!g) { event.reply("Could not fetch server info."); return; }

        dpp::embed embed = dpp::embed()
            .set_title("Server Info - " + g->name)
            .set_color(0x3498db)
            .set_timestamp(time(nullptr));

        std::string icon_url = g->get_icon_url();
        if (!icon_url.empty()) {
            embed.set_thumbnail(icon_url);
        }

        embed.add_field("Owner", "<@" + std::to_string(g->owner_id) + ">", true);
        embed.add_field("Members", std::to_string(g->member_count), true);
        embed.add_field("Channels", std::to_string(g->channels.size()), true);
        embed.add_field("Roles", std::to_string(g->roles.size()), true);
        embed.add_field("Created at", snowflake_to_date(g->id), true);
        embed.add_field("Server ID", std::to_string(g->id), true);

        event.reply(dpp::message(event.command.channel_id, embed));
    }

    else if (cmd == "userinfo") {
        dpp::snowflake user_id = event.command.usr.id;
        if (event.get_parameter("user").index() != 0) {
            user_id = std::get<dpp::snowflake>(event.get_parameter("user"));
        }

        dpp::guild* g = dpp::find_guild(event.command.guild_id);
        if (!g) { event.reply("Could not fetch guild."); return; }

        auto it = g->members.find(user_id);
        if (it == g->members.end()) {
            event.reply("Member not found in this server.");
            return;
        }

        const dpp::guild_member& gm = it->second;
        dpp::user* u = dpp::find_user(user_id);
        if (!u) { event.reply("User not found."); return; }

        dpp::embed embed = dpp::embed()
            .set_title("User Info - " + u->format_username())
            .set_color(0x2ecc71)
            .set_timestamp(time(nullptr));

        std::string avatar_url = u->get_avatar_url();
        if (!avatar_url.empty()) embed.set_thumbnail(avatar_url);

        embed.add_field("ID", std::to_string(u->id), true);
        embed.add_field("Nickname", gm.get_nickname().empty() ? "None" : gm.get_nickname(), true);

        // Top role
        if (!gm.get_roles().empty()) {
            dpp::snowflake top_role_id = gm.get_roles().back();
            embed.add_field("Top Role", "<@&" + std::to_string(top_role_id) + ">", true);
        }

        embed.add_field("Account Created", snowflake_to_date(u->id), true);

        // Joined at
        if (gm.joined_at > 0) {
            time_t jt = gm.joined_at;
            char buf[64];
            struct tm tm_buf;
            gmtime_r(&jt, &tm_buf);
            strftime(buf, sizeof(buf), "%b %d, %Y", &tm_buf);
            embed.add_field("Joined Server", std::string(buf), true);
        }

        event.reply(dpp::message(event.command.channel_id, embed));
    }

    else if (cmd == "avatar") {
        dpp::snowflake user_id = event.command.usr.id;
        if (event.get_parameter("user").index() != 0) {
            user_id = std::get<dpp::snowflake>(event.get_parameter("user"));
        }

        dpp::user* u = dpp::find_user(user_id);
        if (!u) { event.reply("User not found."); return; }

        std::string url = u->get_avatar_url(0, dpp::i_png, true);
        if (url.empty()) url = u->get_default_avatar_url();

        dpp::embed embed = dpp::embed()
            .set_title(u->global_name + "'s avatar")
            .set_color(0x2ecc71)
            .set_image(url);

        event.reply(dpp::message(event.command.channel_id, embed));
    }

    else if (cmd == "help") {
        dpp::embed embed = dpp::embed()
            .set_title("Bot Commands")
            .set_color(0x3498db)
            .set_timestamp(time(nullptr));

        embed.add_field("Utility",
            "`/ping` - Check latency\n"
            "`/hello` - Say hello\n"
            "`/serverinfo` - Server info\n"
            "`/userinfo` - User info\n"
            "`/avatar` - Show avatar\n"
            "`/roleinfo` - Role info\n"
            "`/uptime` - Bot uptime\n"
            "`/help` - This message",
            false);

        embed.add_field("Moderation",
            "`/kick` - Kick a member\n"
            "`/ban` - Ban a member\n"
            "`/unban` - Unban a user\n"
            "`/mute` - Timeout a member\n"
            "`/unmute` - Remove timeout\n"
            "`/clear` - Delete messages\n"
            "`/slowmode` - Set slowmode\n"
            "`/lock` - Lock channel\n"
            "`/unlock` - Unlock channel\n"
            "`/warn` - Warn a user",
            false);

        embed.add_field("Fun",
            "`/roll` - Roll a dice\n"
            "`/eightball` - Magic 8-ball\n"
            "`/coinflip` - Flip a coin\n"
            "`/choose` - Random choice\n"
            "`/quote` - Random quote\n"
            "`/poll` - Create a poll\n"
            "`/rps` - Rock Paper Scissors\n"
            "`/math` - Math calculator\n"
            "`/remind` - Set reminder\n"
            "`/embed` - Custom embed\n"
            "`/trivia` - Programming quiz",
            false);

        embed.add_field("Dev Tools",
            "`/code` - Syntax highlight code\n"
            "`/base64` - Base64 encode/decode\n"
            "`/hash` - SHA-256 hash\n"
            "`/timestamp` - Unix timestamp converter\n"
            "`/color` - Color preview + RGB/HSL\n"
            "`/urlencode` - URL encode/decode\n"
            "`/json` - Format/validate JSON\n"
            "`/timer` - Pomodoro focus timer\n"
            "`/snippet` - Save/get code snippets",
            false);

        event.reply(dpp::message(event.command.channel_id, embed));
    }

    else if (cmd == "uptime") {
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - bot_start_time);
        event.reply("Bot has been online for **" + format_duration(elapsed) + "**");
    }

    else if (cmd == "roleinfo") {
        dpp::snowflake role_id = std::get<dpp::snowflake>(event.get_parameter("role"));
        dpp::role* r = dpp::find_role(role_id);
        if (!r) { event.reply("Role not found."); return; }

        dpp::guild* g = dpp::find_guild(event.command.guild_id);
        int member_count = 0;
        if (g) {
            for (auto& [uid, member] : g->members) {
                auto roles = member.get_roles();
                if (std::find(roles.begin(), roles.end(), role_id) != roles.end()) {
                    member_count++;
                }
            }
        }

        // Format color as hex
        std::stringstream color_hex;
        color_hex << "#" << std::hex << std::uppercase << r->colour;

        dpp::embed embed = dpp::embed()
            .set_title("Role Info - " + r->name)
            .set_color(r->colour)
            .set_timestamp(time(nullptr));

        embed.add_field("ID", std::to_string(r->id), true);
        embed.add_field("Color", color_hex.str(), true);
        embed.add_field("Members", std::to_string(member_count), true);
        embed.add_field("Position", std::to_string(r->position), true);
        embed.add_field("Mentionable", r->is_mentionable() ? "Yes" : "No", true);
        embed.add_field("Hoisted", r->is_hoisted() ? "Yes" : "No", true);
        embed.add_field("Created at", snowflake_to_date(r->id), true);

        event.reply(dpp::message(event.command.channel_id, embed));
    }
}

} // namespace cmd_utility
