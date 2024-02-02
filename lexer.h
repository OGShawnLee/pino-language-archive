#ifndef LEXER_H
#define LEXER_H

#include <map>
#include <vector>
#include "utils.h"
#include "types.h"

enum class BynaryOperator {
  ADDITION,
  SUBTRACTION,
  MULTIPLICATION,
  DIVISION,
  MODULUS,
};

std::map<BynaryOperator, std::string> BINARY_OPERATOR_NAME_MAP = {
  {BynaryOperator::ADDITION, "Addition"},
  {BynaryOperator::SUBTRACTION, "Subtraction"},
  {BynaryOperator::MULTIPLICATION, "Multiplication"},
  {BynaryOperator::DIVISION, "Division"},
  {BynaryOperator::MODULUS, "Modulus"},
};

std::map<std::string, BynaryOperator> BINARY_OPERATOR_MAP = {
  {"+", BynaryOperator::ADDITION},
  {"-", BynaryOperator::SUBTRACTION},
  {"*", BynaryOperator::MULTIPLICATION},
  {"/", BynaryOperator::DIVISION},
  {"%", BynaryOperator::MODULUS},
};

enum class BuiltInType {
  INT_TYPE,
  STR_TYPE,
  BOOL_TYPE,
};

std::map<std::string, BuiltInType> BUILT_IN_TYPE_MAP = {
  {"int", BuiltInType::INT_TYPE},
  {"str", BuiltInType::STR_TYPE},
  {"bool", BuiltInType::BOOL_TYPE},
};

std::map<BuiltInType, std::string> BUILT_IN_TYPE_NAME_MAP = {
  {BuiltInType::INT_TYPE, "Integer"},
  {BuiltInType::STR_TYPE, "String"},
  {BuiltInType::BOOL_TYPE, "Boolean"},
};

enum class Keyword {
  FN_KEYWORD,
  VAL_KEYWORD,
  VAR_KEYWORD,
  RETURN_KEYWORD,
};

std::map<std::string, Keyword> KEYWORD_MAP = {
  {"fn", Keyword::FN_KEYWORD},
  {"val", Keyword::VAL_KEYWORD},
  {"var", Keyword::VAR_KEYWORD},
  {"return", Keyword::RETURN_KEYWORD},
};

std::map<Keyword, std::string> KEYWORD_NAME_MAP = {
  {Keyword::FN_KEYWORD, "Function Keyword"},
  {Keyword::VAL_KEYWORD, "Constant Keyword"},
  {Keyword::VAR_KEYWORD, "Variable Keyword"},
  {Keyword::RETURN_KEYWORD, "Return Keyword"},
};

enum class Literal {
  NUMERIC_LITERAL,
  BOOL_LITERAL,
  STR_LITERAL,
  STR_LITERAL_WITH_INJECTION,
};

std::map<Literal, std::string> LITERAL_NAME_MAP = {
  {Literal::BOOL_LITERAL, "Boolean Literal"},
  {Literal::NUMERIC_LITERAL, "Numeric Literal"},
  {Literal::STR_LITERAL, "String Literal"},
  {Literal::STR_LITERAL_WITH_INJECTION, "String Literal With Injection"},
};

std::map<std::string, std::string> LITERAL_TO_TYPE = {
  {LITERAL_NAME_MAP[Literal::BOOL_LITERAL], "bool"},
  {LITERAL_NAME_MAP[Literal::NUMERIC_LITERAL], "int"},
  {LITERAL_NAME_MAP[Literal::STR_LITERAL], "str"},
  {LITERAL_NAME_MAP[Literal::STR_LITERAL_WITH_INJECTION], "str"},
};

enum class Marker {
  EQUAL_SIGN,
  DOLLAR_SIGN,
  STR_MARKER,
  OPEN_PARENTHESIS,
  CLOSE_PARENTHESIS,
  OPEN_CURLY_BRACE,
  CLOSE_CURLY_BRACE,
  DUOBLE_DOT,
  COMMA,
  PLUS,
  MINUS,
  ASTERISK,
  SLASH,
  PERCENT,
};

std::map<char, Marker> MARKER_MAP = {
  {'=', Marker::EQUAL_SIGN},
  {'$', Marker::DOLLAR_SIGN},
  {'"', Marker::STR_MARKER},
  {'(', Marker::OPEN_PARENTHESIS},
  {')', Marker::CLOSE_PARENTHESIS},
  {'{', Marker::OPEN_CURLY_BRACE},
  {'}', Marker::CLOSE_CURLY_BRACE},
  {':', Marker::DUOBLE_DOT},
  {',', Marker::COMMA},
  {'+', Marker::PLUS},
  {'-', Marker::MINUS},
  {'*', Marker::ASTERISK},
  {'/', Marker::SLASH},
  {'%', Marker::PERCENT},
};

std::map<Marker, std::string> MARKER_NAME_MAP = {
  {Marker::EQUAL_SIGN, "Equal Sign"},
  {Marker::DOLLAR_SIGN, "String Injection"},
  {Marker::STR_MARKER, "String Marker"},
  {Marker::OPEN_PARENTHESIS, "Open Parenthesis"},
  {Marker::CLOSE_PARENTHESIS, "Close Parenthesis"},
  {Marker::OPEN_CURLY_BRACE, "Open Curly Brace"},
  {Marker::CLOSE_CURLY_BRACE, "Close Curly Brace"},
  {Marker::DUOBLE_DOT, "Double Dot"},
  {Marker::COMMA, "Comma"},
  {Marker::PLUS, "Plus"},
  {Marker::MINUS, "Minus"},
  {Marker::ASTERISK, "Asterisk"},
  {Marker::SLASH, "Slash"},
  {Marker::PERCENT, "Percent"},
};

enum class TokenType {
  IDENTIFIER,
  KEYWORD,
  LITERAL,
  MARKER,
  BUILT_IN_TYPE,
  BINARY_OPERATOR
};

std::map<TokenType, std::string> TOKEN_TYPE_MAP = {
  {TokenType::IDENTIFIER, "Identifier"},
  {TokenType::KEYWORD, "Keyword"},
  {TokenType::LITERAL, "Literal"},
  {TokenType::MARKER, "Marker"},
  {TokenType::BUILT_IN_TYPE, "Built In Type"},
  {TokenType::BINARY_OPERATOR, "Binary Operator"},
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
    static bool is_bool_literal(std::string buffer) {
      return buffer == "true" || buffer == "false";
    }

    static bool is_binary_operator(std::string buffer) {
      return BINARY_OPERATOR_MAP.count(buffer) > 0;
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

    static std::string get_binary_operator_name(std::string buffer) {
      BynaryOperator binary_operator = BINARY_OPERATOR_MAP[buffer];
      return BINARY_OPERATOR_NAME_MAP[binary_operator];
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
        token.name = Lexer::get_literal_name(Literal::NUMERIC_LITERAL);
        token.type = TokenType::LITERAL;
        return token;
      } 

      if (Lexer::is_valid_identifier(buffer) == false) {
        throw std::runtime_error("invalid Identifier: " + buffer);
      }

      Token token;
      token.value = buffer;

      if (Lexer::is_keyword(buffer)) {
        token.name = Lexer::get_keyword_name(buffer);
        token.type = TokenType::KEYWORD;
      } else if (Lexer::is_bool_literal(buffer)) {
        token.name = Lexer::get_literal_name(Literal::BOOL_LITERAL);
        token.type = TokenType::LITERAL;
      } else if (Lexer::is_built_in_type(buffer)) {
        token.name = Lexer::get_built_in_type_name(buffer);
        token.type = TokenType::BUILT_IN_TYPE;
      } else {
        token.name = TOKEN_TYPE_MAP[TokenType::IDENTIFIER];
        token.type = TokenType::IDENTIFIER;
      }

      return token;
    }

    static Token handle_str_injection(std::string line, size_t index) {
      Token token;
      token.type = TokenType::IDENTIFIER;
      token.name = MARKER_NAME_MAP[Marker::DOLLAR_SIGN];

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

    static ResultStream<Token> lex_str_literal(std::string line, size_t index_start) {
      ResultStream<Token> result;
      Token str_token;
      str_token.type = TokenType::LITERAL;
      str_token.name = Lexer::get_literal_name(Literal::STR_LITERAL);
      result.stream.push_back(str_token);

      // + 1 to skip the opening quote 
      for (size_t i = index_start + 1; i < line.length(); i++) {
        char character = line[i];

        if (Lexer::is_marker(character)) {
          Marker marker = Lexer::get_marker(character);

          if (marker == Marker::STR_MARKER) {
            result.index_end = i;
            return result;
          }

          if (marker == Marker::DOLLAR_SIGN && Lexer::is_next_char_alpha(line, i)) {
            Token injection = Lexer::handle_str_injection(line, i);
            result.stream.push_back(injection);
            result.stream[0].name = Lexer::get_literal_name(Literal::STR_LITERAL_WITH_INJECTION);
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
            case Marker::STR_MARKER: {
              ResultStream<Token> result = Lexer::lex_str_literal(line, i);
              stream.insert(stream.end(), result.stream.begin(), result.stream.end());
              i = result.index_end;
              break;
            }
            default:
              Token token;
              token.value = std::string(1, character);
              
              if (Lexer::is_binary_operator(token.value)) {
                token.type = TokenType::BINARY_OPERATOR;
                token.name = Lexer::get_binary_operator_name(token.value);
              } else {
                token.type = TokenType::MARKER;
                token.name = Lexer::get_marker_name(marker);
              }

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

    static std::vector<Token> lex_file(std::string file_name) {
      std::vector<Token> stream;
     
      each_line(file_name, [&](std::string line) {
        std::vector<Token> line_stream = Lexer::lex(line);
        stream.insert(stream.end(), line_stream.begin(), line_stream.end());
      });

      return stream;
    }
};

#endif