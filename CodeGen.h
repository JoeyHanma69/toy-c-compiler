#pragma once

#include <memory>
#include <string>
#include <utility>

#include "AST.h"

class CodeGen {
    std::string out;

    void genExpr(const Expr* expr) {
        if (auto* intExpr = dynamic_cast<const IntExpr*>(expr)) {
            out += "    push " + std::to_string(intExpr->val) + "\n";
        } else if (auto* binExpr = dynamic_cast<const BinaryExpr*>(expr)) {
            genExpr(binExpr->left.get());
            genExpr(binExpr->right.get());
            out += "    pop rbx\n";
            out += "    pop rax\n";
            if (binExpr->op == '+') out += "    add rax, rbx\n";
            if (binExpr->op == '-') out += "    sub rax, rbx\n";
            if (binExpr->op == '*') out += "    imul rax, rbx\n";
            out += "    push rax\n";
        }
    }

public:
    std::string generate(const ReturnStmt& stmt) {
        out.clear();
        out += ".intel_syntax noprefix\n.globl main\nmain:\n";
        genExpr(stmt.expr.get());
        out += "    pop rax\n"; // final result into return register
        out += "    ret\n";
        return out;
    }
};
