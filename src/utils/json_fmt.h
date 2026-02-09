#pragma once

#include <string>

// ── Simple JSON formatter ────────────────────────────────────────────────

inline std::string format_json(const std::string& input) {
    std::string result;
    int indent = 0;
    bool in_string = false;
    bool escape_next = false;

    for (size_t i = 0; i < input.size(); i++) {
        char c = input[i];
        if (escape_next) {
            result += c;
            escape_next = false;
            continue;
        }
        if (c == '\\' && in_string) {
            result += c;
            escape_next = true;
            continue;
        }
        if (c == '"') {
            in_string = !in_string;
            result += c;
            continue;
        }
        if (in_string) {
            result += c;
            continue;
        }
        // Skip whitespace outside strings
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') continue;

        if (c == '{' || c == '[') {
            result += c;
            result += '\n';
            indent += 2;
            result += std::string(indent, ' ');
        } else if (c == '}' || c == ']') {
            result += '\n';
            indent -= 2;
            if (indent < 0) indent = 0;
            result += std::string(indent, ' ');
            result += c;
        } else if (c == ',') {
            result += c;
            result += '\n';
            result += std::string(indent, ' ');
        } else if (c == ':') {
            result += ": ";
        } else {
            result += c;
        }
    }
    return result;
}
