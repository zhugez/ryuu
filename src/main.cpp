#include <dpp/dpp.h>
#include <iostream>
#include <string>
#include <set>

#include "helpers.h"
#include "globals.h"
#include "commands/register.h"
#include "commands/utility.h"
#include "commands/moderation.h"
#include "commands/fun.h"
#include "commands/devtools.h"
#include "handlers/button_click.h"

// ── Command routing sets ─────────────────────────────────────────────────

static const std::set<std::string> utility_cmds = {
    "ping", "hello", "serverinfo", "userinfo", "avatar", "help", "uptime", "roleinfo"
};

static const std::set<std::string> moderation_cmds = {
    "kick", "ban", "unban", "mute", "unmute", "clear", "slowmode", "lock", "unlock", "warn"
};

static const std::set<std::string> fun_cmds = {
    "roll", "eightball", "coinflip", "choose", "quote", "poll", "rps", "math", "remind", "embed", "trivia"
};

static const std::set<std::string> devtools_cmds = {
    "code", "base64", "hash", "timestamp", "color", "urlencode", "json", "timer", "snippet"
};

// ── Main ─────────────────────────────────────────────────────────────────

int main() {
    std::string token = load_token();

    dpp::cluster bot(token, dpp::i_default_intents | dpp::i_guild_members);

    bot.on_log(dpp::utility::cout_logger());

    // ── Register slash commands on ready ──
    bot.on_ready([&bot](const dpp::ready_t& event) {
        if (dpp::run_once<struct register_cmds>()) {
            std::cout << "Bot is online as " << bot.me.format_username()
                      << " (ID: " << bot.me.id << ")\n";

            bot.set_presence(dpp::presence(dpp::ps_online, dpp::at_game, "/help for commands"));

            // Clear any old global commands
            bot.global_bulk_command_delete();

            auto cmds = build_commands(bot.me.id);

            // Register commands per-guild (instant update)
            bot.current_user_get_guilds([&bot, cmds](const dpp::confirmation_callback_t& cb) {
                if (cb.is_error()) {
                    std::cerr << "Failed to get guilds: " << cb.get_error().message << "\n";
                    return;
                }
                auto guilds = std::get<dpp::guild_map>(cb.value);
                for (auto& [guild_id, guild] : guilds) {
                    bot.guild_bulk_command_create(cmds, guild_id);
                    std::cout << "Registered " << cmds.size() << " commands in guild: " << guild.name << "\n";
                }
            });
        }
    });

    // ── Route slash commands to handlers ──
    bot.on_slashcommand([&bot](const dpp::slashcommand_t& event) {
        const std::string cmd = event.command.get_command_name();

        if (utility_cmds.count(cmd)) {
            cmd_utility::handle(bot, event, cmd);
        } else if (moderation_cmds.count(cmd)) {
            cmd_moderation::handle(bot, event, cmd);
        } else if (fun_cmds.count(cmd)) {
            cmd_fun::handle(bot, event, cmd);
        } else if (devtools_cmds.count(cmd)) {
            cmd_devtools::handle(bot, event, cmd);
        }
    });

    // ── Handle button clicks ──
    bot.on_button_click([](const dpp::button_click_t& event) {
        handler_button::handle(event);
    });

    bot.start(dpp::st_wait);
    return 0;
}
