#ifndef LEXER_H
#define LEXER_H

#include <map>
#include <vector>
#include "utils.h"

enum BuiltInType {
  int_type,
  str_type,
  bool_type,
};

std::map<std::string, BuiltInType> BUILT_IN_TYPE_MAP = {
  {"int", BuiltInType::int_type},
  {"str", BuiltInType::str_type},
  {"bool", BuiltInType::bool_type},
};

std::map<BuiltInType, std::string> BUILT_IN_TYPE_NAME_MAP = {
  {BuiltInType::int_type, "Integer"},
  {BuiltInType::str_type, "String"},
  {BuiltInType::bool_type, "Boolean"},
};

enum Keyword {
  fn_keyword,
  val_keyword,
  var_keyword,
  return_keyword,
};

std::map<std::string, Keyword> KEYWORD_MAP = {
  {"fn", Keyword::fn_keyword},
  {"val", Keyword::val_keyword},
  {"var", Keyword::var_keyword},
  {"return", Keyword::return_keyword},
};

std::map<Keyword, std::string> KEYWORD_NAME_MAP = {
  {Keyword::fn_keyword, "Function Keyword"},
  {Keyword::val_keyword, "Constant Keyword"},
  {Keyword::var_keyword, "Variable Keyword"},
  {Keyword::return_keyword, "Return Keyword"},
};

enum Literal {
  numeric_literal,
  bool_literal,
  str_literal,
};

std::map<Literal, std::string> LITERAL_NAME_MAP = {
  {Literal::bool_literal, "Boolean Literal"},
  {Literal::numeric_literal, "Numeric Literal"},
  {Literal::str_literal, "String Literal"},
};

enum Marker {
  equal_sign,
  dollar_sign,
  str_marker,
  parenthesis_open,
  parenthesis_close,
  curly_brace_open,
  curly_brace_close,
  double_dot,
  comma,
};

std::map<char, Marker> MARKER_MAP = {
  {'=', Marker::equal_sign},
  {'$', Marker::dollar_sign},
  {'"', Marker::str_marker},
  {'(', Marker::parenthesis_open},
  {')', Marker::parenthesis_close},
  {'{', Marker::curly_brace_open},
  {'}', Marker::curly_brace_close},
  {':', Marker::double_dot},
  {',', Marker::comma},
};

std::map<Marker, std::string> MARKER_NAME_MAP = {
  {Marker::equal_sign, "Equal Sign"},
  {Marker::dollar_sign, "String Injection"},
  {Marker::str_marker, "String Marker"},
  {Marker::parenthesis_open, "Parenthesis Open"},
  {Marker::parenthesis_close, "Parenthesis Close"},
  {Marker::curly_brace_open, "Curly Brace Open"},
  {Marker::curly_brace_close, "Curly Brace Close"},
  {Marker::double_dot, "Double Dot"},
  {Marker::comma, "Comma"},
};

enum TokenType {
  identifier,
  keyword,
  literal,
  marker,
  built_in_type
};

std::map<TokenType, std::string> TOKEN_TYPE_MAP = {
  {TokenType::identifier, "Identifier"},
  {TokenType::keyword, "Keyword"},
  {TokenType::literal, "Literal"},
  {TokenType::marker, "Marker"},
  {TokenType::built_in_type, "Built In Type"},
};

class Token {
  public:
    TokenType type;
    std::string value;
    std::string name;

    void print() const {
      println("Token {");
      println("  type: " + TOKEN_TYPE_MAP[type]);
      println("  value: " + value);
      println("  name: " + name);
      println("}");
    }
};

class Lexer {
  private:
    struct Result {
      Token token;
      size_t index_end;
    };

    struct ResultStream {
      std::vector<Token> stream;
      size_t index_end;
    };

    static bool is_bool_literal(std::string buffer) {
      return buffer == "true" || buffer == "false";
    }

    static bool is_built_in_type(std::string buffer) {
      return BUILT_IN_TYPE_MAP.count(buffer) > 0;
    }

    static bool is_keyword(std::string buffer) {
      return KEYWORD_MAP.count(buffer) > 0;
    }

    static bool is_marker(char character) {
      return MARKER_MAP.count(character) > 0;
    }

    static bool is_next_char_alpha(std::string line, size_t index) {
      return index + 1 < line.length() && isalpha(line[index + 1]);
    }

    static bool is_numeric_literal(std::string buffer) {
      if (is_whitespace(buffer)) return false;

      for (int i = 0; i < buffer.length(); i++) {
        if (isdigit(buffer[i])) continue;
        return false;
      }

      return true;
    }

    static bool is_valid_identifier_char(char character) {
      if (isalpha(character) || isdigit(character)) return true;
      if (character == '_' || character == '$') return true;
      return false;
    }

    static bool is_valid_identifier(std::string buffer) {
      if (isdigit(buffer[0]) || is_whitespace(buffer)) return false;

      for (char character : buffer) {
        if (is_valid_identifier_char(character)) continue;
        return false;
      }

      return true;
    }

    static std::string get_built_in_type_name(std::string buffer) {
      BuiltInType built_in_type = BUILT_IN_TYPE_MAP[buffer];
      return BUILT_IN_TYPE_NAME_MAP[built_in_type];
    }

    static Keyword get_keyword(std::string buffer) {
      return KEYWORD_MAP[buffer];
    }

    static std::string get_keyword_name(std::string buffer) {
      Keyword keyword = Lexer::get_keyword(buffer);
      return KEYWORD_NAME_MAP[keyword];
    }

    static std::string get_literal_name(Literal literal) {
      return LITERAL_NAME_MAP[literal];
    }

    static Marker get_marker(char character) {
      return MARKER_MAP[character];
    }

    static std::string get_marker_name(Marker marker) {
      return MARKER_NAME_MAP[marker];
    }

    static Token handle_buffer(std::string buffer) {
      if (Lexer::is_numeric_literal(buffer)) {
        Token token;
        token.value = buffer;
        token.name = Lexer::get_literal_name(Literal::numeric_literal);
        token.type = TokenType::literal;
        return token;
      } 

      if (Lexer::is_valid_identifier(buffer) == false) {
        throw std::runtime_error("invalid identifier: " + buffer);
      }

      Token token;
      token.value = buffer;

      if (Lexer::is_keyword(buffer)) {
        token.name = Lexer::get_keyword_name(buffer);
        token.type = TokenType::keyword;
      } else if (Lexer::is_bool_literal(buffer)) {
        token.name = Lexer::get_literal_name(Literal::bool_literal);
        token.type = TokenType::literal;
      } else if (Lexer::is_built_in_type(buffer)) {
        token.name = Lexer::get_built_in_type_name(buffer);
        token.type = TokenType::built_in_type;
      } else {
        token.name = TOKEN_TYPE_MAP[TokenType::identifier];
        token.type = TokenType::identifier;
      }

      return token;
    }

    static Token handle_str_injection(std::string line, size_t index) {
      Token token;
      token.type = TokenType::identifier;
      token.name = MARKER_NAME_MAP[Marker::dollar_sign];

      // + 1 to skip the dollar sign
      for (size_t i = index + 1; i < line.length(); i++) {
        char character = line[i];

        if (Lexer::is_valid_identifier_char(character) == false) {
          return token;
        }

        token.value += character;
      }

      return token;
    }

    static ResultStream lex_str_literal(std::string line, size_t index_start) {
      ResultStream result;
      Token str_token;
      str_token.type = TokenType::literal;
      str_token.name = Lexer::get_literal_name(Literal::str_literal);
      result.stream.push_back(str_token);

      // + 1 to skip the opening quote 
      for (size_t i = index_start + 1; i < line.length(); i++) {
        char character = line[i];

        if (Lexer::is_marker(character)) {
          Marker marker = Lexer::get_marker(character);

          if (marker == Marker::str_marker) {
            result.index_end = i;
            return result;
          }

          if (marker == Marker::dollar_sign && Lexer::is_next_char_alpha(line, i)) {
            Token injection = Lexer::handle_str_injection(line, i);
            result.stream.push_back(injection);
          } 
        }

        result.stream[0].value += character;
      }

      throw std::runtime_error("unterminated string literal");
    }

  public:
    static std::vector<Token> lex(std::string line) {
      std::vector<Token> stream;
      std::string buffer = "";

      // add termination char to ensure last token is lexed
      line += " "; 

      for (size_t i = 0; i < line.length(); i++) {
        char character = line[i];

        if (is_whitespace(character)) {
          if (is_whitespace(buffer)) continue;

          Token token = Lexer::handle_buffer(buffer);
          stream.push_back(token);
          buffer = "";

          continue;
        }

        if (Lexer::is_marker(character)) {
          if (is_whitespace(buffer) == false) {
            Token token = Lexer::handle_buffer(buffer);
            stream.push_back(token);
            buffer = "";
          } 

          Marker marker = Lexer::get_marker(character);

          switch (marker) {
            case Marker::str_marker: {
              ResultStream result = Lexer::lex_str_literal(line, i);
              stream.insert(stream.end(), result.stream.begin(), result.stream.end());
              i = result.index_end;
              break;
            }
            default:
              Token token;
              token.type = TokenType::marker;
              token.value = std::string(1, character);
              token.name = Lexer::get_marker_name(marker);
              stream.push_back(token);
              break;
          }

          buffer = "";
          continue;
        } 

        buffer += character;
      }

      return stream;
    }
};

#endif