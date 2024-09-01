#pragma once

#include "Common.h"
#include "Statement.cpp"
#include "Expression.cpp"

class Parser {
  public: 
    static std::vector<std::unique_ptr<Statement>> parse_line(const std::string &line) {
      std::vector<Token> tokens = Lexer::tokenize_line(line);
      std::vector<std::unique_ptr<Statement>> program;

      for (size_t i = 0; i < tokens.size(); i++) {
        Token token = tokens[i];

        switch (token.get_type()) {
          case Token::Type::KEYWORD: {
            PeekPtr<Statement> node = Statement::handle_keyword(tokens, i);
            program.push_back(std::move(node.value));
            i = node.index;
          } break;
          case Token::Type::LITERAL: 
          case Token::Type::IDENTIFIER: {
            PeekPtr<Expression> node = Expression::build(tokens, i);
            program.push_back(std::move(node.value));
            i = node.index;
          } break;
          default:
            println("Unhandled Token Type");
            break;
        }
      }

      return program;
    }

    static Statement parse_file(const std::string &file_path) {
      std::vector<Token> tokens = Lexer::tokenize_file(file_path);
      Statement program;

      for (size_t i = 0; i < tokens.size(); i++) {
        Token token = tokens[i];

        switch (token.get_type()) {
          case Token::Type::KEYWORD: {
            PeekPtr<Statement> node = Statement::handle_keyword(tokens, i);
            program.add_child(std::move(node.value));
            i = node.index;
          } break;
          case Token::Type::LITERAL: 
          case Token::Type::IDENTIFIER: {
            PeekPtr<Expression> node = Expression::build(tokens, i);
            program.add_child(std::move(node.value));
            i = node.index;
          } break;
          default:
            println("Unhandled Token Type");
            break;
        }
      }

      return program;
    }
};