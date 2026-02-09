#pragma once

#include <dpp/dpp.h>
#include <vector>
#include <string>

// ── Slash command registration ───────────────────────────────────────────
// Builds the vector of all 38 slash commands

inline std::vector<dpp::slashcommand> build_commands(dpp::snowflake app_id) {
    std::vector<dpp::slashcommand> cmds;

    // ── Utility ──
    cmds.push_back(dpp::slashcommand("ping", "Check the bot's latency", app_id));
    cmds.push_back(dpp::slashcommand("hello", "Say hello to the bot", app_id));
    cmds.push_back(dpp::slashcommand("serverinfo", "Display server information", app_id));

    {
        dpp::slashcommand c("userinfo", "Display info about a user", app_id);
        c.add_option(dpp::command_option(dpp::co_user, "user", "The user to inspect", false));
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("avatar", "Show a user's avatar", app_id);
        c.add_option(dpp::command_option(dpp::co_user, "user", "The user", false));
        cmds.push_back(c);
    }

    // ── Moderation ──
    {
        dpp::slashcommand c("kick", "Kick a member from the server", app_id);
        c.add_option(dpp::command_option(dpp::co_user, "user", "Member to kick", true));
        c.add_option(dpp::command_option(dpp::co_string, "reason", "Reason for kick", false));
        c.set_default_permissions(dpp::p_kick_members);
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("ban", "Ban a member from the server", app_id);
        c.add_option(dpp::command_option(dpp::co_user, "user", "Member to ban", true));
        c.add_option(dpp::command_option(dpp::co_string, "reason", "Reason for ban", false));
        c.set_default_permissions(dpp::p_ban_members);
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("unban", "Unban a user by their ID", app_id);
        c.add_option(dpp::command_option(dpp::co_string, "user_id", "User ID to unban", true));
        c.set_default_permissions(dpp::p_ban_members);
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("mute", "Timeout a member (in minutes)", app_id);
        c.add_option(dpp::command_option(dpp::co_user, "user", "Member to mute", true));
        c.add_option(dpp::command_option(dpp::co_integer, "minutes", "Duration in minutes", false));
        c.add_option(dpp::command_option(dpp::co_string, "reason", "Reason", false));
        c.set_default_permissions(dpp::p_moderate_members);
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("unmute", "Remove timeout from a member", app_id);
        c.add_option(dpp::command_option(dpp::co_user, "user", "Member to unmute", true));
        c.set_default_permissions(dpp::p_moderate_members);
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("clear", "Delete messages (1-100)", app_id);
        c.add_option(dpp::command_option(dpp::co_integer, "amount", "Number of messages to delete", false));
        c.set_default_permissions(dpp::p_manage_messages);
        cmds.push_back(c);
    }

    // ── Fun ──
    {
        dpp::slashcommand c("roll", "Roll a dice", app_id);
        c.add_option(dpp::command_option(dpp::co_integer, "sides", "Number of sides (default 6)", false));
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("eightball", "Ask the magic 8-ball a question", app_id);
        c.add_option(dpp::command_option(dpp::co_string, "question", "Your question", true));
        cmds.push_back(c);
    }
    cmds.push_back(dpp::slashcommand("coinflip", "Flip a coin", app_id));
    {
        dpp::slashcommand c("choose", "Let the bot choose between options", app_id);
        c.add_option(dpp::command_option(dpp::co_string, "options", "Comma-separated options", true));
        cmds.push_back(c);
    }
    cmds.push_back(dpp::slashcommand("quote", "Get a random inspirational quote", app_id));

    // ── New Utility ──
    cmds.push_back(dpp::slashcommand("help", "Show all available commands", app_id));
    cmds.push_back(dpp::slashcommand("uptime", "Show how long the bot has been online", app_id));
    {
        dpp::slashcommand c("roleinfo", "Display info about a role", app_id);
        c.add_option(dpp::command_option(dpp::co_role, "role", "The role to inspect", true));
        cmds.push_back(c);
    }

    // ── New Moderation ──
    {
        dpp::slashcommand c("slowmode", "Set slowmode for a channel", app_id);
        c.add_option(dpp::command_option(dpp::co_integer, "seconds", "Slowmode delay in seconds (0 to disable)", true));
        c.set_default_permissions(dpp::p_manage_channels);
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("lock", "Lock a channel (prevent @everyone from sending messages)", app_id);
        c.add_option(dpp::command_option(dpp::co_string, "reason", "Reason for locking", false));
        c.set_default_permissions(dpp::p_manage_channels);
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("unlock", "Unlock a previously locked channel", app_id);
        c.set_default_permissions(dpp::p_manage_channels);
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("warn", "Warn a user (sends an embed to the current channel)", app_id);
        c.add_option(dpp::command_option(dpp::co_user, "user", "User to warn", true));
        c.add_option(dpp::command_option(dpp::co_string, "reason", "Reason for warning", true));
        c.set_default_permissions(dpp::p_moderate_members);
        cmds.push_back(c);
    }

    // ── New Fun ──
    {
        dpp::slashcommand c("poll", "Create a quick poll", app_id);
        c.add_option(dpp::command_option(dpp::co_string, "question", "Poll question", true));
        c.add_option(dpp::command_option(dpp::co_string, "options", "Comma-separated options (leave empty for Yes/No)", false));
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("rps", "Play rock-paper-scissors with the bot", app_id);
        c.add_option(
            dpp::command_option(dpp::co_string, "choice", "Your choice", true)
                .add_choice(dpp::command_option_choice("Rock", std::string("rock")))
                .add_choice(dpp::command_option_choice("Paper", std::string("paper")))
                .add_choice(dpp::command_option_choice("Scissors", std::string("scissors")))
        );
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("math", "Evaluate a math expression", app_id);
        c.add_option(dpp::command_option(dpp::co_string, "expression", "Math expression (e.g. 2+3*4)", true));
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("remind", "Set a reminder", app_id);
        c.add_option(dpp::command_option(dpp::co_integer, "minutes", "Remind after how many minutes", true));
        c.add_option(dpp::command_option(dpp::co_string, "message", "What to remind you about", true));
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("embed", "Create a custom embed message", app_id);
        c.add_option(dpp::command_option(dpp::co_string, "title", "Embed title", true));
        c.add_option(dpp::command_option(dpp::co_string, "description", "Embed description", true));
        c.add_option(dpp::command_option(dpp::co_string, "color", "Hex color (e.g. ff0000)", false));
        c.set_default_permissions(dpp::p_manage_messages);
        cmds.push_back(c);
    }

    // ── Dev Tools ──
    {
        dpp::slashcommand c("code", "Format code in a syntax-highlighted block", app_id);
        c.add_option(dpp::command_option(dpp::co_string, "language", "Programming language", true));
        c.add_option(dpp::command_option(dpp::co_string, "code", "Your code", true));
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("base64", "Encode or decode Base64", app_id);
        c.add_option(
            dpp::command_option(dpp::co_string, "action", "Encode or Decode", true)
                .add_choice(dpp::command_option_choice("Encode", std::string("encode")))
                .add_choice(dpp::command_option_choice("Decode", std::string("decode")))
        );
        c.add_option(dpp::command_option(dpp::co_string, "text", "Text to encode/decode", true));
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("hash", "Hash text with SHA-256", app_id);
        c.add_option(dpp::command_option(dpp::co_string, "text", "Text to hash", true));
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("timestamp", "Convert a Unix timestamp to a readable date", app_id);
        c.add_option(dpp::command_option(dpp::co_string, "unix", "Unix timestamp (or 'now')", true));
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("color", "Preview a color from hex code", app_id);
        c.add_option(dpp::command_option(dpp::co_string, "hex", "Hex color (e.g. ff5733 or #ff5733)", true));
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("urlencode", "URL encode or decode text", app_id);
        c.add_option(
            dpp::command_option(dpp::co_string, "action", "Encode or Decode", true)
                .add_choice(dpp::command_option_choice("Encode", std::string("encode")))
                .add_choice(dpp::command_option_choice("Decode", std::string("decode")))
        );
        c.add_option(dpp::command_option(dpp::co_string, "text", "Text to encode/decode", true));
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("json", "Format and validate a JSON string", app_id);
        c.add_option(dpp::command_option(dpp::co_string, "input", "JSON string to format", true));
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("timer", "Set a Pomodoro focus timer", app_id);
        c.add_option(dpp::command_option(dpp::co_integer, "minutes", "Focus duration (default 25)", false));
        cmds.push_back(c);
    }
    {
        dpp::slashcommand c("snippet", "Save or retrieve a code snippet", app_id);
        c.add_option(
            dpp::command_option(dpp::co_string, "action", "Action", true)
                .add_choice(dpp::command_option_choice("Save", std::string("save")))
                .add_choice(dpp::command_option_choice("Get", std::string("get")))
                .add_choice(dpp::command_option_choice("List", std::string("list")))
                .add_choice(dpp::command_option_choice("Delete", std::string("delete")))
        );
        c.add_option(dpp::command_option(dpp::co_string, "name", "Snippet name", false));
        c.add_option(dpp::command_option(dpp::co_string, "code", "Code to save", false));
        cmds.push_back(c);
    }
    cmds.push_back(dpp::slashcommand("trivia", "Answer a random programming trivia question", app_id));

    return cmds;
}
