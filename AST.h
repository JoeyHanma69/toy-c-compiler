#pragma once

#include <memory>
#include <utility>

struct Expr {
    virtual ~Expr() = default;
}; 

struct IntExpr : Expr { 
    int val; 
    IntExpr(int v) : val(v) {}
}; 

struct BinaryExpr : Expr { 
    char op; 
    std::unique_ptr<Expr> left, right; 
    BinaryExpr(char o, std::unique_ptr<Expr> l, std::unique_ptr<Expr> r) 
        : op(o), left(std::move(l)), right(std::move(r)) {}
}; 

struct ReturnStmt { 
    std::unique_ptr<Expr> expr; 
    ReturnStmt(std::unique_ptr<Expr> e) : expr(std::move(e)) {}
};