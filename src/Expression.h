#pragma once

#include "Lexer.h"
#include "Statement.cpp"

class Expression : public Statement {
  public:
    enum Variant {
      LITERAL,
      IDENTIFIER,
    };

  protected:
    Variant variant;
    std::string value;

  public:
    Expression();

    static PeekPtr<Expression> build(const std::vector<Token> &tokens, size_t index);

    void print(size_t indent = 0) const override;
};