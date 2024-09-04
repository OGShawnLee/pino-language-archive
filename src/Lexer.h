#pragma once

#include "Common.h"
#include <algorithm>
#include <functional>
#include <map>
#include <iostream>
#include <string>
#include <vector>

class Token {
  public:
    enum class Keyword {
      CONSTANT,
      VARIABLE,
      FUNCTION,
      RETURN,
      MATCH,
      WHEN,
      IF,
      ELSE,
      LOOP,
      IN,
      CONTINUE,
      BREAK,
      ENUM,
      STRUCT,
    };
    enum class Literal {
      BOOLEAN,
      FLOAT,
      INTEGER,
      STRING,
    };
    enum class Operator {
      ASSIGNMENT,
      ADDITION,
      SUBTRACTION,
      MULTIPLICATION,
      DIVISION,
      MODULUS,
      EQUALITY,
      INEQUALITY,
      GREATER_THAN,
      LESS_THAN,
      GREATER_THAN_OR_EQUAL,
      LESS_THAN_OR_EQUAL,
      AND,
      OR,
      NOT,
    };
    enum class Marker {
      BRACKET_OPEN,
      BRACKET_CLOSE,
      CURLY_OPEN,
      CURLY_CLOSE,
      COLON,
      COMMA,
      PARENTHESIS_OPEN,
      PARENTHESIS_CLOSE,
      STRING_QUOTE,
      STRING_INJECTION,
    };
    enum class Type {
      IDENTIFIER,
      KEYWORD,
      LITERAL,
      MARKER,
      OPERATOR,
    };
  
  private:
    Type type;
    std::string value;
    std::vector<std::string> children;
    static const std::map<std::string, Keyword> KEYWORD_MAPPING;
    static const std::map<char, Marker> MARKER_MAPPING;
    static const std::map<std::string, Operator> OPERATOR_MAPPING;
    static const std::map<Type, std::string> TYPE_NAME_MAPPING;

  public:
    Token(Type type, const std::string &value) : type(type), value(value) {}

    void add_child(const std::string &child) {
      children.push_back(child);
    }

    static Token from_buffer(const std::string &str) {
      if (is_keyword(str)) {
        return Token(Type::KEYWORD, str);
      }

      if (is_boolean_literal(str) || is_numeric_literal(str) || is_float_literal(str)) {
        return Token(Type::LITERAL, str);
      }

      return Token(Type::IDENTIFIER, str);
    }

    Keyword get_keyword() const {
      return KEYWORD_MAPPING.at(value);
    }

    Marker get_marker() const {
      return MARKER_MAPPING.at(value[0]);
    }

    Operator get_operator() const {
      return OPERATOR_MAPPING.at(value);
    }

    Type get_type() const {
      return type;
    }

    std::string get_value() const {
      return value;
    }

    std::vector<std::string> get_children() const {
      return children;
    }

    static bool is_boolean_literal(const std::string &str) {
      return str == "true" || str == "false";
    }

    static bool is_float_literal(const std::string &str) {
      size_t dot = std::count(str.begin(), str.end(), '.');
      
      if (dot > 1) {
        return false;
      }

      return std::all_of(str.begin(), str.end(), [](char character) {
        return std::isdigit(character) || character == '.';
      });
    }

    static bool is_keyword(const std::string &str) {
      return KEYWORD_MAPPING.count(str) > 0;
    }

    static bool is_marker(const char &character) {
      return MARKER_MAPPING.count(character) > 0;
    }

    static bool is_numeric_literal(const std::string &str) {
      return std::all_of(str.begin(), str.end(), [](char character) {
        return std::isdigit(character);
      });
    }

    static bool is_operator(const std::string &str) {
      return OPERATOR_MAPPING.count(str) > 0;
    }

    static bool is_valid_char_id(const char &character) {
      return std::isalnum(character) || character == '_';
    }

    static bool is_whitespace(const char &character) {
      return character == ' ' || character == '\t' || character == '\n';
    }

    static bool is_whitespace(const std::string &str) {
      return std::all_of(str.begin(), str.end(), [](char character) {
        return is_whitespace(character);
      });
    }

    bool is_given_marker(Marker marker) const {
      return type == Type::MARKER && get_marker() == marker;
    }

    bool is_given_type(Type type) const {
      return this->type == type;
    }

    bool has_children() const {
      return children.size() > 0;
    }

    void print() const {
      if (children.size() > 0) {
        println("  " + TYPE_NAME_MAPPING.at(type) + " { ");
        println("    value: " + value);
        println("    children: [");
        for (const std::string &child : children) {
          println("      " + child);
        }
        println("    ]"); 
        printf("  }\n");
      } else {
        printf("  %s { %s }\n", TYPE_NAME_MAPPING.at(type).c_str(), value.c_str());
      }
    }
};

const std::map<std::string, Token::Keyword> Token::KEYWORD_MAPPING  = {
  {"val", Token::Keyword::CONSTANT},
  {"var", Token::Keyword::VARIABLE},
  {"fn", Token::Keyword::FUNCTION},
  {"return", Token::Keyword::RETURN},
  {"match", Token::Keyword::MATCH},
  {"when", Token::Keyword::WHEN},
  {"if", Token::Keyword::IF},
  {"else", Token::Keyword::ELSE},
  {"for", Token::Keyword::LOOP},
  {"in", Token::Keyword::IN},
  {"continue", Token::Keyword::CONTINUE},
  {"break", Token::Keyword::BREAK},
  {"enum", Token::Keyword::ENUM},
  {"struct", Token::Keyword::STRUCT},
};
const std::map<char, Token::Marker> Token::MARKER_MAPPING = {
  {'(', Token::Marker::PARENTHESIS_OPEN},
  {')', Token::Marker::PARENTHESIS_CLOSE},
  {'{', Token::Marker::CURLY_OPEN},
  {'}', Token::Marker::CURLY_CLOSE},
  {'[', Token::Marker::BRACKET_OPEN},
  {']', Token::Marker::BRACKET_CLOSE},
  {':', Token::Marker::COLON},
  {',', Token::Marker::COMMA},
  {'"', Token::Marker::STRING_QUOTE},
  {'#', Token::Marker::STRING_INJECTION},
};
const std::map<std::string, Token::Operator> Token::OPERATOR_MAPPING = {
  {"=", Token::Operator::ASSIGNMENT},
  {"+", Token::Operator::ADDITION},
  {"-", Token::Operator::SUBTRACTION},
  {"*", Token::Operator::MULTIPLICATION},
  {"/", Token::Operator::DIVISION},
  {"%", Token::Operator::MODULUS},
  {"==", Token::Operator::EQUALITY},
  {"!=", Token::Operator::INEQUALITY},
  {">", Token::Operator::GREATER_THAN},
  {"<", Token::Operator::LESS_THAN},
  {">=", Token::Operator::GREATER_THAN_OR_EQUAL},
  {"<=", Token::Operator::LESS_THAN_OR_EQUAL},
  {"and", Token::Operator::AND},
  {"or", Token::Operator::OR},
  {"not", Token::Operator::NOT},
};
const std::map<Token::Type, std::string> Token::TYPE_NAME_MAPPING = {
  {Token::Type::IDENTIFIER, "Identifier"},
  {Token::Type::KEYWORD, "Keyword"},
  {Token::Type::LITERAL, "Literal"},
  {Token::Type::MARKER, "Marker"},
  {Token::Type::OPERATOR, "Operator"},
};

class Lexer {
  static bool is_valid_id_char(char character) {
    return std::isalnum(character) || character == '_';
  }

  static Peek<std::string> handle_str_injection(const std::string &line, size_t index) {
    std::string buffer;

    for (size_t i = index + 1; i < line.size(); i++) {
      char character = line[i];

      if (not Token::is_valid_char_id(character)) {
        return { buffer, i - 1 };
      }

      buffer += character;
    }

    throw std::runtime_error("Unterminated String Injection");
  }

  static Peek<Token> handle_str_literal(const std::string &line, size_t index) {
    std::string buffer;
    std::vector<std::string> children;

    for (size_t i = index + 1; i < line.size(); i++) {
      char character = line[i];

      if (character == '"') {
        Peek<Token> result = { Token(Token::Type::LITERAL, buffer), i };
        for (const std::string &child : children) {
          result.value.add_child(child);
        }
        return result;
      }

      if (character == '#') {
        bool is_next_alpha = is_next(line, i, [](char character) {
          return std::isalpha(character);
        });
        
        if (is_next_alpha) {
          Peek<std::string> injection = handle_str_injection(line, i);
          children.push_back(injection.value);
          buffer += "#" + injection.value;
          i = injection.index;
          continue;
        }
      }

      buffer += character;
    }

    throw std::runtime_error("Unterminated String Literal");
  }

  public:
    static std::vector<Token> tokenize_file(const std::string &file_path) {
      std::vector<Token> collection;
      each_line(file_path, [&](const std::string &line) {
        std::vector<Token> tokens = tokenize_line(line);
        collection.insert(collection.end(), tokens.begin(), tokens.end());
      });
      return collection;
    }

    static std::vector<Token> tokenize_line(const std::string &line) {
      std::vector<Token> collection;
      std::string buffer;
      std::string final_line = line + " ";

      for (size_t i = 0; i < final_line.size(); i++) {
        char character = final_line[i];

        if (Token::is_whitespace(character)) {
          if (Token::is_whitespace(buffer)) continue;

          collection.push_back(Token::from_buffer(buffer));
          buffer = "";
          continue;
        }

        if (Token::is_operator(std::string(1, character))) {
          
          if (not Token::is_whitespace(buffer)) {
            collection.push_back(Token::from_buffer(buffer));
          }

          Token token = Token(Token::Type::OPERATOR, std::string(1, character));
          collection.push_back(token);
          buffer = "";
          continue;
        }

        if (Token::is_marker(character)) {
          Token token = Token(Token::Type::MARKER, std::string(1, character));

          if (not Token::is_whitespace(buffer)) {
            collection.push_back(Token::from_buffer(buffer));
          }

          switch (token.get_marker()) {
            case Token::Marker::STRING_QUOTE: {
              Peek<Token> peek = handle_str_literal(line, i);
              collection.push_back(peek.value);
              i = peek.index;
              buffer = "";
              continue;
            }
            default: { 
              collection.push_back(token);
              buffer = "";
              continue;
            }
          }
        }

        buffer += character;
      }

      return collection;
    }  
};