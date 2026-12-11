#pragma once

#include "Lexer.h"
#include "Expression.h"

class If : public Statement {
  std::unique_ptr<Expression> condition;
  std::unique_ptr<Block> body;

  public:
    If();

    static PeekPtr<If> build(const std::vector<Token> &tokens, size_t index);

    void print(size_t indent = 0) const override;
};