#include <iostream>
#include <memory>
#include <string>

#include "Lexer.hpp"
#include "Parser.hpp"
#include "Program.hpp"
#include "Token.hpp"
#include "utils/Error.hpp"

int main() {
  Lexer lexer;
  Parser parser;
  Program program;

  std::string line;
  while (std::getline(std::cin, line)) {
    if (line.empty()) {
      continue;
    }
    try {
      TokenStream tokens = lexer.tokenize(line);
      if (tokens.empty()) continue;

      const Token* firstToken = tokens.peek();
      if (firstToken->type == TokenType::RUN) {
        program.run();
      } else if (firstToken->type == TokenType::LIST) {
        program.list();
      } else if (firstToken->type == TokenType::CLEAR) {
        program.clear();
      } else if (firstToken->type == TokenType::QUIT) {
        break;
      } else if (firstToken->type == TokenType::HELP) {
        std::cout << "HELP\n";
      } else {
        ParsedLine parsed = parser.parseLine(tokens, line);
        if (parsed.getLine().has_value()) {
          int lineNum = parsed.getLine().value();
          auto stmt = parsed.fetchStatement();
          if (stmt) {
            program.addStmt(lineNum, std::move(stmt));
          } else {
            program.removeStmt(lineNum);
          }
        } else {
          auto stmt = parsed.fetchStatement();
          if (stmt) {
            program.execute(stmt.get());
          }
        }
      }
    } catch (const BasicError& e) {
      std::cout << e.message() << "\n";
    }
  }
  return 0;
}