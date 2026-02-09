#pragma once

#include <dpp/dpp.h>
#include <string>
#include <vector>

// ── Moderation command handlers ──────────────────────────────────────────

namespace cmd_moderation {

inline void handle(dpp::cluster& bot, const dpp::slashcommand_t& event, const std::string& cmd) {

    if (cmd == "kick") {
        dpp::snowflake target = std::get<dpp::snowflake>(event.get_parameter("user"));
        std::string reason = "No reason provided";
        if (event.get_parameter("reason").index() != 0) {
            reason = std::get<std::string>(event.get_parameter("reason"));
        }

        if (target == event.command.usr.id) {
            event.reply("You can't kick yourself!");
            return;
        }

        bot.guild_member_kick(event.command.guild_id, target,
            [event, target, reason](const dpp::confirmation_callback_t& cb) {
                if (cb.is_error()) {
                    event.reply("Failed to kick: " + cb.get_error().message);
                } else {
                    event.reply("**<@" + std::to_string(target) + ">** has been kicked. Reason: " + reason);
                }
            });
    }

    else if (cmd == "ban") {
        dpp::snowflake target = std::get<dpp::snowflake>(event.get_parameter("user"));
        std::string reason = "No reason provided";
        if (event.get_parameter("reason").index() != 0) {
            reason = std::get<std::string>(event.get_parameter("reason"));
        }

        if (target == event.command.usr.id) {
            event.reply("You can't ban yourself!");
            return;
        }

        bot.guild_ban_add(event.command.guild_id, target, 0,
            [event, target, reason](const dpp::confirmation_callback_t& cb) {
                if (cb.is_error()) {
                    event.reply("Failed to ban: " + cb.get_error().message);
                } else {
                    event.reply("**<@" + std::to_string(target) + ">** has been banned. Reason: " + reason);
                }
            });
    }

    else if (cmd == "unban") {
        std::string user_id_str = std::get<std::string>(event.get_parameter("user_id"));
        dpp::snowflake target;
        try {
            target = dpp::snowflake(std::stoull(user_id_str));
        } catch (...) {
            event.reply("Invalid user ID.");
            return;
        }

        bot.guild_ban_delete(event.command.guild_id, target,
            [event, user_id_str](const dpp::confirmation_callback_t& cb) {
                if (cb.is_error()) {
                    event.reply("Failed to unban: " + cb.get_error().message);
                } else {
                    event.reply("User `" + user_id_str + "` has been unbanned.");
                }
            });
    }

    else if (cmd == "mute") {
        dpp::snowflake target = std::get<dpp::snowflake>(event.get_parameter("user"));
        int64_t minutes = 5;
        if (event.get_parameter("minutes").index() != 0) {
            minutes = std::get<int64_t>(event.get_parameter("minutes"));
        }
        std::string reason = "No reason provided";
        if (event.get_parameter("reason").index() != 0) {
            reason = std::get<std::string>(event.get_parameter("reason"));
        }

        if (target == event.command.usr.id) {
            event.reply("You can't mute yourself!");
            return;
        }

        auto timeout_until = time(nullptr) + (minutes * 60);

        bot.guild_member_timeout(event.command.guild_id, target, timeout_until,
            [event, target, minutes, reason](const dpp::confirmation_callback_t& cb) {
                if (cb.is_error()) {
                    event.reply("Failed to mute: " + cb.get_error().message);
                } else {
                    event.reply("**<@" + std::to_string(target) + ">** has been muted for " +
                                std::to_string(minutes) + " minute(s). Reason: " + reason);
                }
            });
    }

    else if (cmd == "unmute") {
        dpp::snowflake target = std::get<dpp::snowflake>(event.get_parameter("user"));

        bot.guild_member_timeout(event.command.guild_id, target, 0,
            [event, target](const dpp::confirmation_callback_t& cb) {
                if (cb.is_error()) {
                    event.reply("Failed to unmute: " + cb.get_error().message);
                } else {
                    event.reply("**<@" + std::to_string(target) + ">** has been unmuted.");
                }
            });
    }

    else if (cmd == "clear") {
        int64_t amount = 5;
        if (event.get_parameter("amount").index() != 0) {
            amount = std::get<int64_t>(event.get_parameter("amount"));
        }
        if (amount < 1 || amount > 100) {
            event.reply("Please provide a number between 1 and 100.");
            return;
        }

        bot.messages_get(event.command.channel_id, 0, 0, 0, static_cast<uint32_t>(amount),
            [&bot, event](const dpp::confirmation_callback_t& cb) {
                if (cb.is_error()) {
                    event.reply("Failed to fetch messages: " + cb.get_error().message);
                    return;
                }
                auto msgs = std::get<dpp::message_map>(cb.value);
                std::vector<dpp::snowflake> ids;
                for (auto& [id, msg] : msgs) {
                    ids.push_back(id);
                }
                if (ids.empty()) {
                    event.reply("No messages to delete.");
                    return;
                }

                bot.message_delete_bulk(ids, event.command.channel_id,
                    [event, count = ids.size()](const dpp::confirmation_callback_t& cb2) {
                        if (cb2.is_error()) {
                            event.reply("Failed to delete: " + cb2.get_error().message);
                        } else {
                            event.reply("Deleted **" + std::to_string(count) + "** message(s).");
                        }
                    });
            });
    }

    else if (cmd == "slowmode") {
        int64_t seconds = std::get<int64_t>(event.get_parameter("seconds"));
        if (seconds < 0 || seconds > 21600) {
            event.reply("Slowmode must be between 0 and 21600 seconds (6 hours).");
            return;
        }

        dpp::channel ch = event.command.channel;
        ch.set_rate_limit_per_user(static_cast<uint16_t>(seconds));

        bot.channel_edit(ch,
            [event, seconds](const dpp::confirmation_callback_t& cb) {
                if (cb.is_error()) {
                    event.reply("Failed to set slowmode: " + cb.get_error().message);
                } else if (seconds == 0) {
                    event.reply("Slowmode has been **disabled** for this channel.");
                } else {
                    event.reply("Slowmode set to **" + std::to_string(seconds) + " second(s)** for this channel.");
                }
            });
    }

    else if (cmd == "lock") {
        std::string reason = "No reason provided";
        if (event.get_parameter("reason").index() != 0) {
            reason = std::get<std::string>(event.get_parameter("reason"));
        }

        dpp::guild* g = dpp::find_guild(event.command.guild_id);
        if (!g) { event.reply("Could not fetch guild."); return; }

        // Deny SEND_MESSAGES for @everyone role (same ID as guild)
        bot.channel_edit_permissions(event.command.channel_id, g->id, 0, dpp::p_send_messages, false,
            [event, reason](const dpp::confirmation_callback_t& cb) {
                if (cb.is_error()) {
                    event.reply("Failed to lock channel: " + cb.get_error().message);
                } else {
                    dpp::embed embed = dpp::embed()
                        .set_title("Channel Locked")
                        .set_description("This channel has been locked.")
                        .set_color(0xe74c3c)
                        .add_field("Reason", reason, false)
                        .add_field("Locked by", "<@" + std::to_string(event.command.usr.id) + ">", true)
                        .set_timestamp(time(nullptr));
                    event.reply(dpp::message(event.command.channel_id, embed));
                }
            });
    }

    else if (cmd == "unlock") {
        dpp::guild* g = dpp::find_guild(event.command.guild_id);
        if (!g) { event.reply("Could not fetch guild."); return; }

        // Allow SEND_MESSAGES for @everyone role
        bot.channel_edit_permissions(event.command.channel_id, g->id, dpp::p_send_messages, 0, false,
            [event](const dpp::confirmation_callback_t& cb) {
                if (cb.is_error()) {
                    event.reply("Failed to unlock channel: " + cb.get_error().message);
                } else {
                    dpp::embed embed = dpp::embed()
                        .set_title("Channel Unlocked")
                        .set_description("This channel has been unlocked.")
                        .set_color(0x2ecc71)
                        .add_field("Unlocked by", "<@" + std::to_string(event.command.usr.id) + ">", true)
                        .set_timestamp(time(nullptr));
                    event.reply(dpp::message(event.command.channel_id, embed));
                }
            });
    }

    else if (cmd == "warn") {
        dpp::snowflake target = std::get<dpp::snowflake>(event.get_parameter("user"));
        std::string reason = std::get<std::string>(event.get_parameter("reason"));

        if (target == event.command.usr.id) {
            event.reply("You can't warn yourself!");
            return;
        }

        dpp::user* u = dpp::find_user(target);
        std::string username = u ? u->format_username() : std::to_string(target);

        dpp::embed embed = dpp::embed()
            .set_title("User Warned")
            .set_color(0xe67e22)
            .set_timestamp(time(nullptr));

        embed.add_field("User", "<@" + std::to_string(target) + "> (" + username + ")", false);
        embed.add_field("Reason", reason, false);
        embed.add_field("Warned by", "<@" + std::to_string(event.command.usr.id) + ">", true);

        event.reply(dpp::message(event.command.channel_id, embed));
    }
}

} // namespace cmd_moderation
