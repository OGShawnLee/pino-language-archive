#ifndef PARSER_H
#define PARSER_H

#include <map>
#include <memory>
#include <iostream>
#include "lexer.h"
#include "types.h"

enum class StatementType {
  PROGRAM,
  VARIABLE_DECLARATION,
  CONSTANT_DECLARATION,
  FUNCTION_DEFINITION
};

std::map<StatementType, std::string> STATEMENT_NAME = {
  {StatementType::PROGRAM, "Program"},
  {StatementType::VARIABLE_DECLARATION, "Variable Declaration"},
  {StatementType::CONSTANT_DECLARATION, "Constant Declaration"},
  {StatementType::FUNCTION_DEFINITION, "Function Definition"},
};

class Statement {
  public:
    StatementType kind;
    std::vector<std::unique_ptr<Statement>> children;
    std::string name; 
    // not all statements have a name (e.g. programs, blocks, etc.)
    std::string type; 
    // not all statements have a type (e.g. function definitions, blocks, etc.)
    std::string value; 
    // not all statements have a value (e.g. function definitions)

    static std::string get_type_name(StatementType kind) {
      return STATEMENT_NAME[kind];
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

// Common utilities for anything that may have a name, type, and/or value
namespace Entity {
  Result<std::string> get_name(std::vector<Token> stream, size_t index_start) {
    Result<std::string> result;

    for (size_t i = index_start + 1; i < stream.size(); i++) {
      Token token = stream[i];
      
      if (token.type != TokenType::IDENTIFIER) {
        throw token.get_error_message(
          "expecting identifier name", 
          token.value
        );
      }

      result.value = token.value;
      result.index_end = i;
      return result;
    }

    throw stream[index_start].get_error_message(
      "expecting identifier name", 
      stream[index_start].value
    );
  }

  std::string get_type_from_literal(std::string name) {
    return LITERAL_TO_TYPE[name];
  }

  Result<std::string> get_type(std::vector<Token> stream, size_t index_start) {
    Result<std::string> result;
    size_t index = index_start;
    bool has_type_marker = false;
    bool has_assigment = false;

    // checking for type marker or assigment 
    for (size_t i = index_start + 1; i < stream.size(); i++) {
      Token token = stream[i];
      
      if (token.type == TokenType::BUILT_IN_TYPE) {
        throw token.get_error_message(
          "expecting identifier type marker (:) before type", 
          token.value
        );
      }

      if (token.type == TokenType::MARKER) {
        if (MARKER_NAME[Marker::DUOBLE_DOT] == token.name) {
          index = i;
          has_type_marker = true;
          break;
        } 

        if (MARKER_NAME[Marker::EQUAL_SIGN] == token.name) {
          index = i;
          has_assigment = true;
          break;
        }

        throw token.get_error_message(
          "unexpected marker in identifier declaration", 
          token.value
        );
      }
    }

    for (size_t i = index + 1; i < stream.size(); i++) {
      Token token = stream[i];

      if (token.type == TokenType::BUILT_IN_TYPE) {
        if (has_type_marker == false) {
          // val name type ...
          throw token.get_error_message(
            "expecting identifier type marker (:) before type" , 
            token.value
          );
        }

        // val name: type ...
        result.value = token.value;
        result.index_end = i;
        return result;
      }

      if (token.type == TokenType::LITERAL) {
        if (has_assigment == false) {
          // val name ... value
          throw token.get_error_message(
            "missing assigment in identifier declaration", 
            token.value
          );
        }
        
        // val name ... = value
        result.value = get_type_from_literal(token.name);
        // - 1 so that get_literal starts at Token Literal
        result.index_end = i - 1;
        return result;
      }
    }

    throw stream[index_start].get_error_message(
      "expecting identifier type or value", 
      stream[index_start].value
    );
  }

  Result<std::string> get_literal(std::vector<Token> stream, size_t index_start) {
    Result<std::string> result;
    size_t index = index_start;
    bool has_assigment = false;

    // checking for assigment marker
    for (size_t i = index_start; i < stream.size(); i++) {
      Token token = stream[i];
      
      if (token.type == TokenType::BUILT_IN_TYPE) {
        continue;
      }

      if (
        token.type != TokenType::MARKER
        && MARKER_NAME[Marker::EQUAL_SIGN] != token.name
      ) {
        throw token.get_error_message(
          "unexpected token in identifier declaration", 
          token.value
        );
      }

      index = i;
      has_assigment = true;
      break;
    }

    if (has_assigment == false) {
      throw stream[index_start].get_error_message(
        "missing assigment in identifier declaration", 
        stream[index_start].value
      );
    }

    for (size_t i = index + 1; i < stream.size(); i++) {
      Token token = stream[i];
      
      switch (token.type) {
        case TokenType::MARKER: {
          if (MARKER_NAME[Marker::EQUAL_SIGN] != token.name) {
            throw token.get_error_message(
              "unexpected marker in identifier declaration", 
              token.value
            );
          }

          break;
        }
        case TokenType::LITERAL: {
          result.value = token.value;
          result.index_end = i;
          return result;
        }
        default:
          throw token.get_error_message(
            "expecting identifier value", 
            token.value
          );
      }
    }

    throw stream[index_start].get_error_message(
      "expecting identifier value", 
      stream[index_start].value
    );
  }
};

class Function : public Statement {
  public:
    Function() {
      this->kind = StatementType::FUNCTION_DEFINITION;
    }

    static ResultPtr<Function> parse(std::vector<Token> stream, size_t index_start) {
      auto result = ResultPtr<Function>();
      result.ptr->type = "void";

      Result<std::string> name = Entity::get_name(stream, index_start);
      result.ptr->name = name.value;
      result.index_end = name.index_end;

      return result;
    }

    void print(size_t indentation = 0) override {
      std::string indent = get_indentation(indentation);

      println(indent + this->get_type_name(this->kind) + " {");
      println(indent + "  name: " + this->name);
      println(indent + "  type: " + this->type);
      println(indent + "}");
    }
};

class Variable : public Statement {
  private:
    static StatementType get_var_kind(const Token &token) {
      if (KEYWORD_KEY[token.value] == Keyword::VAL_KEYWORD) {
        return StatementType::CONSTANT_DECLARATION;
      } else if (KEYWORD_KEY[token.value] == Keyword::VAR_KEYWORD) {
        return StatementType::VARIABLE_DECLARATION;
      } else {
        throw std::runtime_error("expecting identifier or constant declaration");
      }
    }

  public:
    static ResultPtr<Variable> parse(std::vector<Token> stream, size_t index_start) {
      auto result = ResultPtr<Variable>();
      size_t index = index_start;

      // val or var
      result.ptr->kind = get_var_kind(stream[index_start]);
      
      Result<std::string> name = Entity::get_name(stream, index_start);
      index = name.index_end;
      result.ptr->name = name.value;
      
      Result<std::string> type = Entity::get_type(stream, index);
      index = type.index_end;
      result.ptr->type = type.value;

      Result<std::string> literal = Entity::get_literal(stream, index);
      index = literal.index_end;
      result.ptr->value = literal.value;

      result.index_end = index;
      return result;
    }    

    void print(size_t indentation = 0) override {
      std::string indent = get_indentation(indentation);

      println(indent + this->get_type_name(this->kind) + " {");
      println(indent + "  name: " + this->name);
      println(indent + "  type: " + this->type);
      println(indent + "  value: " + this->value);
      println(indent + "}");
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
          Keyword keyword = get_keyword(token.value);
          
          switch (keyword) {
            case Keyword::VAL_KEYWORD:
            case Keyword::VAR_KEYWORD: {
              auto result = Variable::parse(stream, i);
              node.children.push_back(std::move(result.ptr));
              i = result.index_end;
              break;
            }
            case Keyword::FN_KEYWORD: {
              auto result = Function::parse(stream, i);
              node.children.push_back(std::move(result.ptr));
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