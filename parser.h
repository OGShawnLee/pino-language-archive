#ifndef PARSER_H
#define PARSER_H

#include <map>
#include <memory>
#include <iostream>
#include "lexer.h"

enum class StatementType {
  PROGRAM,
  VARIABLE_DECLARATION,
  CONSTANT_DECLARATION,
  FUNCTION_DEFINITION
};

std::map<StatementType, std::string> STATEMENT_TYPE_NAME_MAP = {
  {StatementType::PROGRAM, "Program"},
  {StatementType::VARIABLE_DECLARATION, "Variable Declaration"},
  {StatementType::CONSTANT_DECLARATION, "Constant Declaration"},
  {StatementType::FUNCTION_DEFINITION, "Function Definition"},
};

class Statement {
  public:
    template <typename T>
    struct Result {
      std::unique_ptr<T> node;
      size_t index_end;

      Result() {
        this->node = std::make_unique<T>();
        this->index_end = 0;
      }
    };

    StatementType kind;
    std::vector<std::unique_ptr<Statement>> children;

    static std::string get_type_name(StatementType kind) {
      return STATEMENT_TYPE_NAME_MAP[kind];
    }

    virtual void print(size_t indentation = 0) {
      std::string indent = get_indentation(indentation);

      println(indent + this->get_type_name(this->kind) + " {");

      for (std::unique_ptr<Statement> &child : this->children) {
        child->print(indentation + 1);
      }

      println(indent + "}");
    }
};

class Identifier : public Statement {
  public:
    std::string name;
    std::string type;
    std::string value;

  void print(size_t indentation = 0) override {
    std::string indent = get_indentation(indentation);

    println(indent + this->get_type_name(this->kind) + " {");
    println(indent + "  name: " + this->name);
    println(indent + "  type: " + this->type);
    println(indent + "  value: " + this->value);
    println(indent + "}");
  }
};

class Function : public Identifier {
  public:
    Function() {
      this->kind = StatementType::FUNCTION_DEFINITION;
      this->value = "NA";
    }

    static Result<Function> parse(std::vector<Token> stream, size_t index_start) {
      auto result = Result<Function>();
      result.node->type = "void";

      for (size_t i = index_start + 1; i < stream.size(); i++) {
        Token token = stream[i];

        result.index_end = i;

        if (token.type == TokenType::IDENTIFIER) {
          result.node->name = token.value;
          return result;
        } 
      }

      return result;
    }
};

class VariableDeclaration : public Identifier {
  private:
    static StatementType get_type(const Token &keyword_token) {
      if (keyword_token.name == KEYWORD_NAME_MAP[Keyword::VAL_KEYWORD]) {
        return StatementType::CONSTANT_DECLARATION;
      } else if (keyword_token.name == KEYWORD_NAME_MAP[Keyword::VAR_KEYWORD]) {
        return StatementType::VARIABLE_DECLARATION;
      } else {
        throw std::runtime_error("expecting variable or constant declaration");
      }
    }

  public:
    static Result<VariableDeclaration> parse(std::vector<Token> stream, size_t index_start) {
      auto result = Result<VariableDeclaration>();

      result.node->kind = get_type(stream[index_start]);

      for (size_t i = index_start + 1; i < stream.size(); i++) {
        Token token = stream[i];

        result.index_end = i;

        if (token.type == TokenType::IDENTIFIER) {
          result.node->name = token.value;
        }

        if (token.type == TokenType::BUILT_IN_TYPE) {
          result.node->type = token.value;
        }

        if (token.type == TokenType::LITERAL) {
          result.node->value = token.value;
          return result;
        }
      }

      return result;
    }    
};

class Parser {
  public:
    static Statement parse(std::vector<Token> stream) {
      Statement node;
      node.kind = StatementType::PROGRAM;
      
      for (size_t i = 0; i < stream.size(); i++) {
        Token token = stream[i];

        if (token.type == TokenType::KEYWORD) {
          Keyword keyword = KEYWORD_MAP[token.value];
          
          switch (keyword) {
            case Keyword::VAL_KEYWORD:
            case Keyword::VAR_KEYWORD: {
              auto result = VariableDeclaration::parse(stream, i);
              node.children.push_back(std::move(result.node));
              i = result.index_end;
              break;
            }
            case Keyword::FN_KEYWORD: {
              auto result = Function::parse(stream, i);
              node.children.push_back(std::move(result.node));
              i = result.index_end;
              break;
            }
            default:
              break;
          }
        }
      }

      return node;
    }
};

#endif