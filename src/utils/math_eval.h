#pragma once

#include <string>
#include <stdexcept>
#include <cctype>

// ── Simple math expression evaluator ─────────────────────────────────────
// Supports +, -, *, /, parentheses via recursive descent parsing

namespace math_eval {

struct Parser {
    const std::string& input;
    size_t pos = 0;

    explicit Parser(const std::string& s) : input(s) {}

    void skip_spaces() {
        while (pos < input.size() && std::isspace(input[pos])) pos++;
    }

    double parse_number() {
        skip_spaces();
        bool negative = false;
        if (pos < input.size() && input[pos] == '-') {
            negative = true;
            pos++;
        }
        if (pos >= input.size() || (!std::isdigit(input[pos]) && input[pos] != '.'))
            throw std::runtime_error("Expected number");
        size_t start = pos;
        while (pos < input.size() && (std::isdigit(input[pos]) || input[pos] == '.')) pos++;
        double val = std::stod(input.substr(start, pos - start));
        return negative ? -val : val;
    }

    double parse_factor() {
        skip_spaces();
        if (pos < input.size() && input[pos] == '(') {
            pos++; // skip '('
            double val = parse_expression();
            skip_spaces();
            if (pos >= input.size() || input[pos] != ')')
                throw std::runtime_error("Missing closing parenthesis");
            pos++; // skip ')'
            return val;
        }
        return parse_number();
    }

    double parse_term() {
        double left = parse_factor();
        skip_spaces();
        while (pos < input.size() && (input[pos] == '*' || input[pos] == '/')) {
            char op = input[pos++];
            double right = parse_factor();
            if (op == '*') left *= right;
            else {
                if (right == 0.0) throw std::runtime_error("Division by zero");
                left /= right;
            }
            skip_spaces();
        }
        return left;
    }

    double parse_expression() {
        double left = parse_term();
        skip_spaces();
        while (pos < input.size() && (input[pos] == '+' || input[pos] == '-')) {
            char op = input[pos++];
            double right = parse_term();
            if (op == '+') left += right;
            else left -= right;
            skip_spaces();
        }
        return left;
    }

    double parse() {
        double result = parse_expression();
        skip_spaces();
        if (pos != input.size())
            throw std::runtime_error("Unexpected character: " + std::string(1, input[pos]));
        return result;
    }
};

inline double evaluate(const std::string& expr) {
    Parser p(expr);
    return p.parse();
}

} // namespace math_eval
