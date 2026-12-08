#pragma once

#include <cctype>
#include <stdexcept>
#include <string>
#include <vector>

enum class TokenType { Return, IntLit, Plus, Minus, Star, Semi, Eof };

struct Token {
    TokenType type;
    std::string value;
};

class Lexer {
    std::string src;
    size_t pos = 0;
public:
    Lexer(const std::string& source) : src(source) {}

    std::vector<Token> tokenize() {
        std::vector<Token> tokens;
        while (pos < src.size()) {
            unsigned char c = static_cast<unsigned char>(src[pos]);
            if (std::isspace(c)) {
                pos++;
            } else if (std::isalpha(c)) {
                std::string word;
                while (pos < src.size() && std::isalpha(static_cast<unsigned char>(src[pos]))) word += src[pos++];
                if (word != "return") throw std::runtime_error("Unknown identifier '" + word + "'");
                tokens.push_back({TokenType::Return, word});
            } else if (std::isdigit(c)) {
                std::string num;
                while (pos < src.size() && std::isdigit(static_cast<unsigned char>(src[pos]))) num += src[pos++];
                tokens.push_back({TokenType::IntLit, num});
            } else if (c == '+') { tokens.push_back({TokenType::Plus, "+"}); pos++; }
            else if (c == '-') { tokens.push_back({TokenType::Minus, "-"}); pos++; }
            else if (c == '*') { tokens.push_back({TokenType::Star, "*"}); pos++; }
            else if (c == ';') { tokens.push_back({TokenType::Semi, ";"}); pos++; }
            else throw std::runtime_error(std::string("Unexpected character '") + src[pos] + "'");
        }
        tokens.push_back({TokenType::Eof, ""});
        return tokens;
    }
};
