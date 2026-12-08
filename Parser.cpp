#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "AST.h"
#include "Lexer.h"

class Parser {
    std::vector<Token> tokens;
    size_t pos = 0;

    const Token& peek() const {
        // Lexer always ends with Eof; stay on it once reached.
        return pos < tokens.size() ? tokens[pos] : tokens.back();
    }

    Token consume() {
        Token t = peek();
        if (pos < tokens.size()) pos++;
        return t;
    }

    std::unique_ptr<Expr> parsePrimary() {
        if (peek().type == TokenType::IntLit) { 
            return std::make_unique<IntExpr>(std::stoi(consume().value));
        } 
        throw std::runtime_error("Expected Integer");
    } 

    std::unique_ptr<Expr> parseTerm() { 
        auto left = parsePrimary(); 
        while(peek().type == TokenType::Star) { 
            consume(); // eat '*' 
            auto right = parsePrimary(); 
            left = std::make_unique<BinaryExpr>('*', std::move(left), std::move(right));
        }
        return left;
    } 

    std::unique_ptr<Expr> parseExpr() { 
        auto left = parseTerm(); 
        while(peek().type == TokenType::Plus) { 
            consume(); // eat '+' 
            auto right = parseTerm(); 
            left = std::make_unique<BinaryExpr>('+', std::move(left), std::move(right));
        } 
        return left;
    }  

    public:  
        Parser(std::vector<Token> t) : tokens(std::move(t)) {
            if (tokens.empty() || tokens.back().type != TokenType::Eof)
                tokens.push_back({TokenType::Eof, ""});
        }
        ReturnStmt parseProgram() { 
            if (consume().type != TokenType::Return) { 
                throw std::runtime_error("Expected 'return'"); 
            } 
            auto expr = parseExpr(); 
            if (consume().type != TokenType::Semi) { 
                throw std::runtime_error("Expected ';'"); 
            } 
            return ReturnStmt(std::move(expr)); 
        }
};