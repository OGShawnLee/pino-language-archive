#pragma once

#include "Lexer.h"
#include "Statement.cpp"
#include "Declaration.h"

class Constant : public Statement {
  std::string name;
  std::string value;

  public:
    Constant();

    void set_name(std::string value);

    static PeekPtr<Constant> build(const std::vector<Token> &tokens, size_t index);

    void print(size_t indent = 0) const override;
};

class Variable : public Statement {
  std::string name;
  std::string value;

  public:
    Variable();

    void set_name(std::string name);
    
    static PeekPtr<Variable> build(const std::vector<Token> &tokens, size_t index);

    void print(size_t indent = 0) const override;
};
