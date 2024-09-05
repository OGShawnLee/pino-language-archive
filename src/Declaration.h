#pragma once

#include "Lexer.h"
#include "Statement.cpp"
#include "Declaration.h"
#include "Expression.h"

class Constant : public Statement {
  std::string name;
  std::unique_ptr<Expression> value;

  public:
    Constant();

    void set_name(std::string value);

    static PeekPtr<Constant> build(const std::vector<Token> &tokens, size_t index);

    void print(size_t indent = 0) const override;
};

class Variable : public Statement {
  std::string name;
  std::unique_ptr<Expression> value;

  public:
    Variable();

    void set_name(std::string name);
    
    static PeekPtr<Variable> build(const std::vector<Token> &tokens, size_t index);

    void print(size_t indent = 0) const override;
};

class Field : public Statement {
  std::string name;
  std::string typing;
  
  public:
    Field();

    Field& set_name(std::string name);
    Field& set_typing(std::string typing);

    static PeekPtr<Field> build(const std::vector<Token> &tokens, size_t index);

    void print(size_t indent = 0) const override;
};

class Struct : public Statement {
  std::string name;
  std::vector<std::unique_ptr<Field>> fields;

  public:
    Struct();

    void set_name(std::string name);

    static PeekPtr<Struct> build(const std::vector<Token> &tokens, size_t index);

    void print(size_t indent = 0) const override;
};

class Function : public Statement {
  std::string name;
  std::vector<std::unique_ptr<Field>> parameters;
  std::unique_ptr<Block> body;

  size_t handle_parameters(const std::vector<Token> &tokens, size_t index);

  public:
    Function();

    void set_name(std::string name);

    static PeekPtr<Function> build(const std::vector<Token> &tokens, size_t index);

    void print(size_t indent = 0) const override;
};