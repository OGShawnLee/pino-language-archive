#ifndef PARSER_H
#define PARSER_H

#include <functional>
#include <map>
#include <memory>
#include <iostream>
#include "lexer.h"
#include "types.h"

enum class StatementType {
  PROGRAM,
  VARIABLE_DECLARATION,
  CONSTANT_DECLARATION,
  FUNCTION_DEFINITION,
  EXPRESSION,
};

std::map<StatementType, std::string> STATEMENT_NAME = {
  {StatementType::PROGRAM, "Program"},
  {StatementType::VARIABLE_DECLARATION, "Variable Declaration"},
  {StatementType::CONSTANT_DECLARATION, "Constant Declaration"},
  {StatementType::FUNCTION_DEFINITION, "Function Definition"},
  {StatementType::EXPRESSION, "Expression"},
};

enum class ExpressionType {
  FN_CALL,
};

std::map<ExpressionType, std::string> EXPRESSION_NAME = {
  {ExpressionType::FN_CALL, "Function Call"},
};

// for some reason the token is corrupted if returned by reference
Result<Token> get_next(
  std::vector<Token> stream,
  size_t index_start,
  // predicate to check if the token is valid
  std::function<bool(Token&)> predicate,
  // function to get the error message
  // params: current_token, next_token
  std::function<std::runtime_error(Token&, Token&)> handle_error,
  std::function<std::runtime_error(Token&)> handle_end_of_input_error
) {
  Token &current_token = stream[index_start];
  if (index_start + 1 >= stream.size()) {
    throw handle_end_of_input_error(current_token);
  }

  Token &next_token = stream[index_start + 1];
  bool is_valid_token = predicate(next_token);

  if (is_valid_token == false) {
    throw handle_error(current_token, next_token);
  }

  Result<Token> result;
  result.value = next_token;
  result.index_end = index_start + 1;
  return result;
}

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

    if (stream[index_start].type == TokenType::IDENTIFIER) {
      result.value = stream[index_start].value;
      result.index_end = index_start;
      return result;
    }

    Result<Token> identifier = get_next(
      stream, 
      index_start, 
      [](Token &token) {
        return token.type == TokenType::IDENTIFIER;
      },
      [](Token &current_token, Token &next_token) {
        return current_token.get_error_message(
          "expecting identifier name", 
          next_token.value
        );
      },
      [](Token &current_token) {
        return current_token.get_error_message(
          "expecting identifier name", 
          current_token.value + " (end of input)"
        );
      }
    );

    result.value = identifier.value.value;
    result.index_end = identifier.index_end;
    return result;
  }

  std::string get_type_from_literal(std::string name) {
    return LITERAL_TO_TYPE[name];
  }

  Result<std::string> get_type(std::vector<Token> stream, size_t index_start) {
    Result<std::string> result;

    // checking for type marker or assigment marker
    // if type marker, then get the type
    // if assigment marker, then get the value and infer the type
    // index_end must be the index before ?assignment marker 

    Result<Token> marker = get_next(
      stream, 
      index_start, 
      [](Token &token) {
        return token.is_given_marker(Marker::DUOBLE_DOT, Marker::EQUAL_SIGN);
      },
      [](Token &current_token, Token &next_token) {
        return current_token.get_error_message(
          "expecting type marker (:) before type or assigment (=) before value", 
          next_token.value
        );
      },
      [](Token &current_token) {
        return current_token.get_error_message(
          "expecting type marker (:) or assigment marker (=)", 
          current_token.value + " (end of input)"
        );
      }
    );

    // got type marker, get the type 
    if (marker.value.is_given_marker(Marker::DUOBLE_DOT)) {
      Result<Token> type = get_next(
        stream, 
        marker.index_end, 
        [](Token &token) {
          return token.type == TokenType::BUILT_IN_TYPE;
        },
        [](Token &current_token, Token &next_token) {
          return current_token.get_error_message(
            "expecting identifier type", 
            next_token.value
          );
        },
        [](Token &current_token) {
          return current_token.get_error_message(
            "expecting identifier type", 
            current_token.value + " (end of input)"
          );
        }
      );

      // index_start = identifier name token
      // marker.index_end = type marker
      // type.index_end = type token (before assigment marker)
      // next = ?assigment marker

      result.value = type.value.value;
      result.index_end = type.index_end;
      return result;
    }

    // got assigment marker, get the value and infer the type
    Result<Token> literal = get_next(
      stream, 
      marker.index_end, 
      [](Token &token) {
        return token.type == TokenType::LITERAL;
      },
      [](Token &current_token, Token &next_token) {
        return current_token.get_error_message(
          "expecting identifier value", 
          next_token.value
        );
      },
      [](Token &current_token) {
        return current_token.get_error_message(
          "expecting identifier value", 
          current_token.value + " (end of input)"
        );
      }
    );

    // index_start = identifier name token (before assigment marker)
    // next = ?assigment marker

    result.value = get_type_from_literal(literal.value.name);
    result.index_end = index_start;
    return result;
  }

  Result<std::string> get_literal(std::vector<Token> stream, size_t index_start) {
    Result<std::string> result;
    
    Result<Token> marker = get_next(
      stream, 
      index_start, 
      [](Token &token) {
        return token.is_given_marker(Marker::EQUAL_SIGN);
      },
      [](Token &current_token, Token &next_token) {
        return current_token.get_error_message(
          "expecting assigment marker (=) before value", 
          next_token.value
        );
      },
      [](Token &current_token) {
        return current_token.get_error_message(
          "expecting assigment marker (=)", 
          current_token.value + " (end of input)"
        );
      }
    );

    Result<Token> literal = get_next(
      stream, 
      marker.index_end, 
      [](Token &token) {
        return token.type == TokenType::LITERAL;
      },
      [](Token &current_token, Token &next_token) {
        return current_token.get_error_message(
          "expecting identifier value", 
          next_token.value
        );
      },
      [](Token &current_token) {
        return current_token.get_error_message(
          "expecting identifier value", 
          current_token.value + " (end of input)"
        );
      }
    );

    result.value = literal.value.value;
    result.index_end = literal.index_end;
    return result;
  }
};

class Function : public Statement {  
  public:
    struct Parameter {
      std::string name;
      std::string type;

      void print(size_t indentation = 0) {
        std::string indent = get_indentation(indentation);
        println(indent + "Parameter {");
        println(indent + "  name: " + this->name);
        println(indent + "  type: " + this->type);
        println(indent + "}");
      }
    };

  private:
    static Result<std::string> get_return_type(std::vector<Token> stream, size_t index_start) {
      Result<std::string> result;

      Result<Token> marker = get_next(
        stream, 
        index_start, 
        [](Token &token) {
          return token.is_given_marker(Marker::DUOBLE_DOT, Marker::OPEN_CURLY_BRACE);
        },
        [](Token &current_token, Token &next_token) {
          return current_token.get_error_message(
            "expecting type marker (:) or open curly brace ({) after fn parameters",
            next_token.value
          );
        },
        [](Token &current_token) {
          return current_token.get_error_message(
            "expecting type marker (:) or open curly brace ({)",
            current_token.value + " (end of input)"
          );
        }
      );

      if (marker.value.is_given_marker(Marker::DUOBLE_DOT)) {
        Result<std::string> type = Entity::get_type(stream, marker.index_end - 1);
        result.value = type.value;
        result.index_end = type.index_end;
        return result;
      }

      result.value = "void";
      result.index_end = index_start;
      return result;
    }

    static ResultStream<Parameter> parse_parameters(std::vector<Token> stream, size_t index_start) {
      ResultStream<Parameter> result;
      size_t index = index_start;

      for (size_t i = index_start; i < stream.size(); i++) {
        Token token = stream[i];
        switch (token.type) {
          case TokenType::IDENTIFIER: {
            // - 1 so that this fn next token gets this identifier token
            auto parameter = handle_parameter(stream, i - 1);
            result.stream.push_back(parameter.value);
            i = parameter.index_end;

            Result<Token> marker = get_comma_or_close_parenthesis(stream, i);

            if (marker.value.is_given_marker(Marker::CLOSE_PARENTHESIS)) {
              result.index_end = marker.index_end;
              return result;
            }
      
            break;
          }
          case TokenType::MARKER: {
            if (token.is_given_marker(Marker::CLOSE_PARENTHESIS)) {
              result.index_end = i + 1;
              return result;
            } 
            
            if (token.is_given_marker(Marker::COMMA)) {
              continue;
            }

            throw token.get_error_message(
              "expecting close parenthesis", 
              token.value
            );
          }
          default:
            throw token.get_error_message(
              "expecting identifier or close parenthesis", 
              token.value
            );
        }
      }

      throw stream[index_start].get_error_message(
        "expecting close parenthesis", 
        stream.back().value
      );
    } 

  public:
    std::vector<Parameter> parameters;

    static Result<Token> get_comma_or_close_parenthesis(std::vector<Token> stream, size_t index_start) {
      return get_next(
        stream, 
        index_start, 
        [](Token &token) {
          return token.is_given_marker(Marker::COMMA, Marker::CLOSE_PARENTHESIS);
        },
        [](Token &current_token, Token &next_token) {
          return current_token.get_error_message(
            "expecting comma or close parenthesis", 
            next_token.value
          );
        },
        [](Token &current_token) {
          return current_token.get_error_message(
            "expecting comma or close parenthesis", 
            current_token.value + " (end of input)"
          );
        }
      );
    }

    static Result<Parameter> handle_parameter(std::vector<Token> stream, size_t index_start) {
      Result<Parameter> result;
      size_t index = index_start;

      Result<std::string> name = Entity::get_name(stream, index);
      index = name.index_end;
      result.value.name = name.value;

      Result<std::string> type = Entity::get_type(stream, index);
      index = type.index_end;
      result.value.type = type.value;
      
      result.index_end = index;
      return result;
    }

    static Result<bool> has_open_parenthesis(std::vector<Token> stream, size_t index_start) {
      Result<Token> parenthesis = get_next(
        stream, 
        index_start, 
        [](Token &token) {
          return token.is_given_marker(Marker::OPEN_PARENTHESIS);
        },
        [](Token &current_token, Token &next_token) {
          return current_token.get_error_message(
            "expecting open parenthesis before parameters", 
            next_token.value
          );
        },
        [](Token &current_token) {
          return current_token.get_error_message(
            "expecting open parenthesis", 
            current_token.value + " (end of input)"
          );
        }
      );

      Result<bool> result;
      result.value = true;
      result.index_end = parenthesis.index_end;
      return result;
    }

    static Result<bool> has_close_parenthesis(std::vector<Token> stream, size_t index_start) {
      Result<Token> parenthesis = get_next(
        stream, 
        index_start, 
        [](Token &token) {
          if (token.type == TokenType::MARKER) {
            return token.is_given_marker(Marker::CLOSE_PARENTHESIS);
          }
          return token.type == TokenType::IDENTIFIER;
        },
        [](Token &current_token, Token &next_token) {
          return current_token.get_error_message(
            "expecting close parenthesis or parameter", 
            next_token.value
          );
        },
        [](Token &current_token) {
          return current_token.get_error_message(
            "expecting close parenthesis or paremeter", 
            current_token.value + " (end of input)"
          );
        }
      );

      Result<bool> result;
      result.value = parenthesis.value.is_given_marker(Marker::CLOSE_PARENTHESIS);
      result.index_end = parenthesis.index_end;
      return result;
    }


    Function() {
      this->kind = StatementType::FUNCTION_DEFINITION;
    }

    static ResultPtr<Function> parse(std::vector<Token> stream, size_t index_start) {
      auto result = ResultPtr<Function>();
      result.ptr->type = "void";

      Result<std::string> name = Entity::get_name(stream, index_start);
      result.ptr->name = name.value;
      result.index_end = name.index_end;

      Result<bool> open_parenthesis = has_open_parenthesis(stream, result.index_end);      
      result.index_end = open_parenthesis.index_end;

      Result<bool> close_parenthesis = has_close_parenthesis(stream, result.index_end);
      result.index_end = close_parenthesis.index_end;


      if (close_parenthesis.value) {
        Result<std::string> return_type = get_return_type(stream, result.index_end);
        result.ptr->type = return_type.value;
        result.index_end = return_type.index_end;
        return result;
      }

      ResultStream<Parameter> parameters = parse_parameters(stream, result.index_end);
      result.ptr->parameters = parameters.stream;
      result.index_end = parameters.index_end;

      Result<std::string> return_type = get_return_type(stream, result.index_end);
      result.ptr->type = return_type.value;
      result.index_end = return_type.index_end;
      
      return result;
    }

    void print(size_t indentation = 0) override {
      std::string indent = get_indentation(indentation);

      println(indent + this->get_type_name(this->kind) + " {");
      println(indent + "  name: " + this->name);
      println(indent + "  type: " + this->type);
      println(indent + "  parameters: [");
      for (Parameter &parameter : this->parameters) {
        parameter.print(indentation + 2);
      }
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

class Expression : public Statement {
  public:
    ExpressionType kind;

    static std::string get_type_name(ExpressionType kind) {
      return EXPRESSION_NAME[kind];
    }
};

enum class ArgumentType {
  LITERAL,
  IDENTIFIER,
};

std::map<ArgumentType, std::string> ARGUMENT_NAME = {
  {ArgumentType::LITERAL, "Literal"},
  {ArgumentType::IDENTIFIER, "Identifier"},
};

struct Argument {
  ArgumentType kind;
  std::string value;

  Argument(Token token) {
    if (token.type == TokenType::LITERAL) {
      this->kind = ArgumentType::LITERAL;
      this->value = token.value;
    } else if (token.type == TokenType::IDENTIFIER) {
      this->kind = ArgumentType::IDENTIFIER;
      this->value = token.value;
    } else {
      throw token.get_error_message(
        "expecting literal or identifier", 
        token.value
      );
    }
  }

  void print(size_t indentation = 0) {
    std::string indent = get_indentation(indentation);
    println(indent + ARGUMENT_NAME[this->kind] + " {");
    println(indent + "  value: " + this->value);
    println(indent + "}");    
  }
};

class FunctionCall : public Expression {
  private:
    static ResultStream<Argument> parse_arguments(std::vector<Token> stream, size_t index_start) {
      ResultStream<Argument> result;
      size_t index = index_start;

      // skip open parenthesis 
      for (size_t i = index_start + 1; i < stream.size(); i++) {
        Token token = stream[i];

        switch (token.type) {
          case TokenType::IDENTIFIER: {
            result.stream.push_back(Argument(token));

            Result<Token> marker = Function::get_comma_or_close_parenthesis(stream, i);
            if (marker.value.is_given_marker(Marker::CLOSE_PARENTHESIS)) {
              result.index_end = i;
              return result;
            }

            break;
          }
          case TokenType::LITERAL: {
            result.stream.push_back(Argument(token));

            Result<Token> marker = Function::get_comma_or_close_parenthesis(stream, i);
            if (marker.value.is_given_marker(Marker::CLOSE_PARENTHESIS)) {
              result.index_end = i;
              return result;
            }

            break;
          }
          case TokenType::MARKER: {
            if (token.is_given_marker(Marker::CLOSE_PARENTHESIS)) {
              result.index_end = i;
              return result;
            }

            if (token.is_given_marker(Marker::COMMA)) {
              continue;
            }

            throw token.get_error_message(
              "expecting close parenthesis", 
              token.value
            );
          }
          default:
            throw token.get_error_message(
              "expecting literal or close parenthesis", 
              token.value
            );
        }
      }

      throw stream[index_start].get_error_message(
        "expecting close parenthesis", 
        stream.back().value
      );
    }

  public:
    std::string name;
    std::vector<Argument> arguments;

    FunctionCall() {
      this->kind = ExpressionType::FN_CALL;
    }

    static bool is_fn_call(std::vector<Token> stream, size_t index_start) {
      if (index_start + 1 >= stream.size()) {
        return false;
      }

      if (stream[index_start].type != TokenType::IDENTIFIER) {
        return false;
      }

      return stream[index_start + 1].is_given_marker(Marker::OPEN_PARENTHESIS);
    }

    static ResultPtr<FunctionCall> parse(std::vector<Token> stream, size_t index_start) {
      auto result = ResultPtr<FunctionCall>();
      size_t index = index_start;

      Result<std::string> name = Entity::get_name(stream, index_start);
      index = name.index_end;
      result.ptr->name = name.value;

      Result<bool> open_parenthesis = Function::has_open_parenthesis(stream, index);
      index = open_parenthesis.index_end;

      ResultStream<Argument> arguments = parse_arguments(stream, index);
      result.ptr->arguments = arguments.stream;
      index = arguments.index_end;

      result.index_end = index;
      return result;
    }

    void print(size_t indentation = 0) override {
      std::string indent = get_indentation(indentation);

      println(indent + this->get_type_name(this->kind) + " {");
      println(indent + "  name: " + this->name);
      println(indent + "  arguments: [");
      for (Argument &argument : this->arguments) {
        argument.print(indentation + 2);
      }
      println(indent + "  ]");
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

        if (token.type == TokenType::IDENTIFIER) {
          if (FunctionCall::is_fn_call(stream, i)) {
            auto result = FunctionCall::parse(stream, i);
            node.children.push_back(std::move(result.ptr));
            i = result.index_end;
            continue;
          } 
        }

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