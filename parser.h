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

    template <typename T>
    struct ResultAny {
      T node;
      size_t index_end;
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

  static ResultAny<std::string> get_name(std::vector<Token> stream, size_t index_start) {
    ResultAny<std::string> result;

    for (size_t i = index_start + 1; i < stream.size(); i++) {
      Token token = stream[i];
      
      if (token.type != TokenType::IDENTIFIER) {
        throw std::runtime_error("unexpected token in variable declaration");
      }

      result.node = token.value;
      result.index_end = i;
      return result;
    }

    throw std::runtime_error("expecting variable name");
  }

  static std::string get_type_from_literal(std::string name) {
    return LITERAL_TO_TYPE[name];
  }

  static ResultAny<std::string> get_type(std::vector<Token> stream, size_t index_start) {
    ResultAny<std::string> result;
    size_t index = index_start;
    bool has_type_marker = false;
    bool has_assigment = false;

    // checking for type marker or assigment 
    for (size_t i = index_start + 1; i < stream.size(); i++) {
      Token token = stream[i];
      
      if (token.type == TokenType::BUILT_IN_TYPE) {
        throw std::runtime_error("expecting variable type marker (:) before type");
      }

      if (token.type == TokenType::MARKER) {
        if (MARKER_NAME_MAP[Marker::DUOBLE_DOT] == token.name) {
          index = i;
          has_type_marker = true;
          break;
        } 

        if (MARKER_NAME_MAP[Marker::EQUAL_SIGN] == token.name) {
          index = i;
          has_assigment = true;
          break;
        }

        throw std::runtime_error("unexpected marker in variable declaration");
      }
    }

    for (size_t i = index + 1; i < stream.size(); i++) {
      Token token = stream[i];

      if (token.type == TokenType::BUILT_IN_TYPE) {
        if (has_type_marker == false) {
          // val name type ...
          throw std::runtime_error("expecting variable type marker (:) before type");
        }

        // val name: type ...
        result.node = token.value;
        result.index_end = i;
        return result;
      }

      if (token.type == TokenType::LITERAL) {
        if (has_assigment == false) {
          // val name ... value
          throw std::runtime_error("missing assigment in variable declaration");
        }
        
        // val name ... = value
        result.node = get_type_from_literal(token.name);
        // - 1 so that get_literal starts at Token Literal
        result.index_end = i - 1;
        return result;
      }
    }

    throw std::runtime_error("expecting variable type or value");
  }

  static ResultAny<std::string> get_literal(std::vector<Token> stream, size_t index_start) {
    ResultAny<std::string> result;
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
        && MARKER_NAME_MAP[Marker::EQUAL_SIGN] != token.name
      ) {
        throw std::runtime_error("unexpected  token in variable declaration");
      }

      index = i;
      has_assigment = true;
      break;
    }

    if (has_assigment == false) {
      throw std::runtime_error("missing assigment in variable declaration");
    }

    for (size_t i = index + 1; i < stream.size(); i++) {
      Token token = stream[i];
      
      switch (token.type) {
        case TokenType::MARKER: {
          if (MARKER_NAME_MAP[Marker::EQUAL_SIGN] != token.name) {
            throw std::runtime_error("unexpected marker in variable declaration");
          }

          break;
        }
        case TokenType::LITERAL: {
          result.node = token.value;
          result.index_end = i;
          return result;
        }
        default:
          throw std::runtime_error("expecting variable value");
      }
    }

    throw std::runtime_error("expecting variable value");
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

class Function : public Identifier {
  public:
    Function() {
      this->kind = StatementType::FUNCTION_DEFINITION;
      this->value = "NA";
    }

    static Result<Function> parse(std::vector<Token> stream, size_t index_start) {
      auto result = Result<Function>();
      result.node->type = "void";

      ResultAny<std::string> name = get_name(stream, index_start);
      result.node->name = name.node;
      result.index_end = name.index_end;

      return result;
    }
};

class VariableDeclaration : public Identifier {
  private:
    static StatementType get_var_kind(const Token &keyword_token) {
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
      size_t index = index_start;

      // val or var
      result.node->kind = get_var_kind(stream[index_start]);
      
      ResultAny<std::string> name = get_name(stream, index_start);
      index = name.index_end;
      result.node->name = name.node;
      
      ResultAny<std::string> type = get_type(stream, index);
      index = type.index_end;
      result.node->type = type.node;

      ResultAny<std::string> literal = get_literal(stream, index);
      index = literal.index_end;
      result.node->value = literal.node;

      result.index_end = index;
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