#pragma once

#include "Lexer.h"
#include "Statement.cpp"

class Expression : public Statement {
  public:
    enum class Variant {
      LITERAL,
      IDENTIFIER,
      FUNCTION_CALL
    };

  protected:
    Variant variant;
    std::string value;

  public:
    Expression();

    static bool is_expression(const std::vector<Token> &tokens, size_t index);

    static PeekPtr<Expression> build(const std::vector<Token> &tokens, size_t index);

    void print(size_t indent = 0) const override;
};

class FunctionCall : public Expression {
  std::vector<std::unique_ptr<Expression>> arguments;

  size_t handle_arguments(const std::vector<Token> &tokens, size_t index);

  public:
    FunctionCall();

    static bool is_function_call(const std::vector<Token> &tokens, size_t index);

    static PeekPtr<FunctionCall> build(const std::vector<Token> &tokens, size_t index);  

    void print(size_t indent = 0) const override;
};