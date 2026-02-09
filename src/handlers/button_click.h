#pragma once

#include <dpp/dpp.h>
#include <string>
#include <vector>

// ── Button click handlers ────────────────────────────────────────────────

namespace handler_button {

inline void handle(const dpp::button_click_t& event) {
    std::string id = event.custom_id;

    // Format: trivia_<correct>_<chosen>
    if (id.rfind("trivia_", 0) == 0) {
        auto parts = id.substr(7); // after "trivia_"
        int correct = parts[0] - '0';
        int chosen = parts[2] - '0';

        std::vector<std::string> labels = {"A", "B", "C", "D"};
        if (chosen == correct) {
            event.reply(
                dpp::message("**Correct!** The answer is **" + labels[correct] + "**.")
                    .set_flags(dpp::m_ephemeral));
        } else {
            event.reply(
                dpp::message("**Wrong!** You picked **" + labels[chosen] +
                    "**, but the correct answer is **" + labels[correct] + "**.")
                    .set_flags(dpp::m_ephemeral));
        }
    }
}

} // namespace handler_button
