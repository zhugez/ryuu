#pragma once

#include <dpp/dpp.h>
#include <string>
#include <vector>
#include <sstream>
#include <cmath>
#include "../helpers.h"
#include "../utils/math_eval.h"
#include "../utils/trivia.h"

// ── Fun command handlers ─────────────────────────────────────────────────

namespace cmd_fun {

inline void handle(dpp::cluster& bot, const dpp::slashcommand_t& event, const std::string& cmd) {

    if (cmd == "roll") {
        int64_t sides = 6;
        if (event.get_parameter("sides").index() != 0) {
            sides = std::get<int64_t>(event.get_parameter("sides"));
        }
        if (sides < 2) {
            event.reply("Dice must have at least 2 sides!");
            return;
        }

        int result = rand_int(1, static_cast<int>(sides));
        event.reply("You rolled a **" + std::to_string(result) + "** (d" + std::to_string(sides) + ")");
    }

    else if (cmd == "eightball") {
        std::string question = std::get<std::string>(event.get_parameter("question"));
        std::vector<std::string> responses = {
            "It is certain.", "It is decidedly so.", "Without a doubt.",
            "Yes, definitely.", "You may rely on it.", "As I see it, yes.",
            "Most likely.", "Outlook good.", "Yes.",
            "Signs point to yes.", "Reply hazy, try again.",
            "Ask again later.", "Better not tell you now.",
            "Cannot predict now.", "Concentrate and ask again.",
            "Don't count on it.", "My reply is no.",
            "My sources say no.", "Outlook not so good.", "Very doubtful.",
        };

        dpp::embed embed = dpp::embed()
            .set_color(0x9b59b6)
            .add_field("Question", question, false)
            .add_field("Answer", rand_choice(responses), false);

        event.reply(dpp::message(event.command.channel_id, embed));
    }

    else if (cmd == "coinflip") {
        std::string result = rand_int(0, 1) ? "Heads" : "Tails";
        event.reply("The coin landed on **" + result + "**!");
    }

    else if (cmd == "choose") {
        std::string input = std::get<std::string>(event.get_parameter("options"));
        std::vector<std::string> options;
        std::istringstream ss(input);
        std::string item;
        while (std::getline(ss, item, ',')) {
            // trim whitespace
            size_t start = item.find_first_not_of(" \t");
            size_t end = item.find_last_not_of(" \t");
            if (start != std::string::npos) {
                options.push_back(item.substr(start, end - start + 1));
            }
        }
        if (options.size() < 2) {
            event.reply("Give me at least 2 options separated by commas!");
            return;
        }
        event.reply("I choose: **" + rand_choice(options) + "**");
    }

    else if (cmd == "quote") {
        struct Quote { std::string text; std::string author; };
        std::vector<Quote> quotes = {
            {"The only way to do great work is to love what you do.", "Steve Jobs"},
            {"Innovation distinguishes between a leader and a follower.", "Steve Jobs"},
            {"Stay hungry, stay foolish.", "Steve Jobs"},
            {"Life is what happens when you're busy making other plans.", "John Lennon"},
            {"The future belongs to those who believe in the beauty of their dreams.", "Eleanor Roosevelt"},
            {"It is during our darkest moments that we must focus to see the light.", "Aristotle"},
            {"Do what you can, with what you have, where you are.", "Theodore Roosevelt"},
            {"In the middle of every difficulty lies opportunity.", "Albert Einstein"},
            {"Believe you can and you're halfway there.", "Theodore Roosevelt"},
            {"The best time to plant a tree was 20 years ago. The second best time is now.", "Chinese Proverb"},
        };
        const auto& q = rand_choice(quotes);

        dpp::embed embed = dpp::embed()
            .set_description("*\"" + q.text + "\"*\n\n-- **" + q.author + "**")
            .set_color(0xf1c40f);

        event.reply(dpp::message(event.command.channel_id, embed));
    }

    else if (cmd == "poll") {
        std::string question = std::get<std::string>(event.get_parameter("question"));

        std::vector<std::string> options;
        if (event.get_parameter("options").index() != 0) {
            std::string input = std::get<std::string>(event.get_parameter("options"));
            std::istringstream ss(input);
            std::string item;
            while (std::getline(ss, item, ',')) {
                size_t start = item.find_first_not_of(" \t");
                size_t end = item.find_last_not_of(" \t");
                if (start != std::string::npos) {
                    options.push_back(item.substr(start, end - start + 1));
                }
            }
        }

        dpp::embed embed = dpp::embed()
            .set_title("Poll")
            .set_color(0x3498db)
            .set_timestamp(time(nullptr))
            .set_footer(dpp::embed_footer().set_text("Poll by " + event.command.usr.format_username()));

        if (options.empty() || options.size() == 1) {
            // Yes/No poll
            embed.set_description("**" + question + "**\n\n:thumbsup: Yes\n:thumbsdown: No");

            event.reply(dpp::message(event.command.channel_id, embed),
                [&bot, event](const dpp::confirmation_callback_t& cb) {
                    if (cb.is_error()) return;
                    auto msg = cb.get<dpp::message>();
                    bot.message_add_reaction(msg, "\xF0\x9F\x91\x8D");
                    bot.message_add_reaction(msg, "\xF0\x9F\x91\x8E");
                });
        } else {
            // Multi-choice poll
            const std::vector<std::string> emojis = {
                "\xF0\x9F\x87\xA6", "\xF0\x9F\x87\xA7", "\xF0\x9F\x87\xA8", "\xF0\x9F\x87\xA9",
                "\xF0\x9F\x87\xAA", "\xF0\x9F\x87\xAB", "\xF0\x9F\x87\xAC", "\xF0\x9F\x87\xAD",
                "\xF0\x9F\x87\xAE", "\xF0\x9F\x87\xAF"
            };
            const std::vector<std::string> emoji_display = {
                "\xF0\x9F\x87\xA6", "\xF0\x9F\x87\xA7", "\xF0\x9F\x87\xA8", "\xF0\x9F\x87\xA9",
                "\xF0\x9F\x87\xAA", "\xF0\x9F\x87\xAB", "\xF0\x9F\x87\xAC", "\xF0\x9F\x87\xAD",
                "\xF0\x9F\x87\xAE", "\xF0\x9F\x87\xAF"
            };
            size_t count = std::min(options.size(), emojis.size());
            std::string desc = "**" + question + "**\n\n";
            for (size_t i = 0; i < count; i++) {
                desc += emoji_display[i] + " " + options[i] + "\n";
            }
            embed.set_description(desc);

            event.reply(dpp::message(event.command.channel_id, embed),
                [&bot, event, count, emojis](const dpp::confirmation_callback_t& cb) {
                    if (cb.is_error()) return;
                    auto msg = cb.get<dpp::message>();
                    for (size_t i = 0; i < count; i++) {
                        bot.message_add_reaction(msg, emojis[i]);
                    }
                });
        }
    }

    else if (cmd == "rps") {
        std::string user_choice = std::get<std::string>(event.get_parameter("choice"));
        std::vector<std::string> choices = {"rock", "paper", "scissors"};
        std::string bot_choice = rand_choice(choices);

        std::string result;
        if (user_choice == bot_choice) {
            result = "It's a **tie**!";
        } else if ((user_choice == "rock" && bot_choice == "scissors") ||
                   (user_choice == "paper" && bot_choice == "rock") ||
                   (user_choice == "scissors" && bot_choice == "paper")) {
            result = "You **win**!";
        } else {
            result = "You **lose**!";
        }

        auto capitalize = [](std::string s) { if (!s.empty()) s[0] = std::toupper(s[0]); return s; };

        dpp::embed embed = dpp::embed()
            .set_title("Rock Paper Scissors")
            .set_color(0x9b59b6)
            .add_field("Your choice", capitalize(user_choice), true)
            .add_field("Bot's choice", capitalize(bot_choice), true)
            .add_field("Result", result, false);

        event.reply(dpp::message(event.command.channel_id, embed));
    }

    else if (cmd == "math") {
        std::string expr = std::get<std::string>(event.get_parameter("expression"));
        try {
            double result = math_eval::evaluate(expr);
            // Format nicely: if result is integer, show without decimals
            std::string result_str;
            if (result == std::floor(result) && std::abs(result) < 1e15) {
                result_str = std::to_string(static_cast<long long>(result));
            } else {
                std::ostringstream oss;
                oss << result;
                result_str = oss.str();
            }
            event.reply("`" + expr + "` = **" + result_str + "**");
        } catch (const std::exception& e) {
            event.reply("Error: " + std::string(e.what()));
        }
    }

    else if (cmd == "remind") {
        int64_t minutes = std::get<int64_t>(event.get_parameter("minutes"));
        std::string message = std::get<std::string>(event.get_parameter("message"));

        if (minutes < 1 || minutes > 1440) {
            event.reply("Please specify between 1 and 1440 minutes (24 hours).");
            return;
        }

        dpp::snowflake user_id = event.command.usr.id;
        dpp::snowflake channel_id = event.command.channel_id;

        event.reply("Got it! I'll remind you in **" + std::to_string(minutes) + " minute(s)**: " + message);

        bot.start_timer([&bot, user_id, channel_id, message](const dpp::timer& timer) {
            bot.message_create(dpp::message(channel_id,
                "**Reminder** for <@" + std::to_string(user_id) + ">: " + message));
            bot.stop_timer(timer);
        }, static_cast<uint64_t>(minutes * 60));
    }

    else if (cmd == "embed") {
        std::string title = std::get<std::string>(event.get_parameter("title"));
        std::string description = std::get<std::string>(event.get_parameter("description"));

        uint32_t color = 0x3498db; // default blue
        if (event.get_parameter("color").index() != 0) {
            std::string color_str = std::get<std::string>(event.get_parameter("color"));
            // Remove '#' prefix if present
            if (!color_str.empty() && color_str[0] == '#') color_str = color_str.substr(1);
            try {
                color = static_cast<uint32_t>(std::stoul(color_str, nullptr, 16));
            } catch (...) {
                event.reply("Invalid color hex. Use format like `ff0000` or `#ff0000`.");
                return;
            }
        }

        dpp::embed embed = dpp::embed()
            .set_title(title)
            .set_description(description)
            .set_color(color)
            .set_timestamp(time(nullptr))
            .set_footer(dpp::embed_footer().set_text("Created by " + event.command.usr.format_username()));

        event.reply(dpp::message(event.command.channel_id, embed));
    }

    else if (cmd == "trivia") {
        const auto& q = rand_choice(trivia_questions);

        dpp::embed embed = dpp::embed()
            .set_title("Programming Trivia")
            .set_color(0x9b59b6)
            .set_description("**" + q.question + "**");

        // Create buttons for each option
        dpp::message msg(event.command.channel_id, embed);
        dpp::component row;
        row.set_type(dpp::cot_action_row);

        std::vector<std::string> labels = {"A", "B", "C", "D"};
        for (int i = 0; i < 4; i++) {
            embed.add_field(labels[i], q.options[i], false);
            dpp::component btn;
            btn.set_type(dpp::cot_button);
            btn.set_label(labels[i]);
            btn.set_id("trivia_" + std::to_string(q.correct) + "_" + std::to_string(i));
            btn.set_style(dpp::cos_primary);
            row.add_component(btn);
        }

        msg.embeds[0] = embed;
        msg.add_component(row);
        event.reply(msg);
    }
}

} // namespace cmd_fun
