#include <exception>
#include <iostream>
#include <string>
#include <vector>

#include "AST.h"
#include "CodeGen.h"
#include "Lexer.h"
#include "Parser.h"

int main() {
    std::string sourceCode = "return 2 + 3 * 4 - 1;";

    try {
        Lexer lexer(sourceCode);
        std::vector<Token> tokens = lexer.tokenize();

        Parser parser(tokens);
        ReturnStmt stmt = parser.parseProgram();

        CodeGen codeGen;
        std::string assembly = codeGen.generate(stmt);

        std::cout << assembly << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
