#pragma once

#include "Lexer.h"
#include "memory"

class Statement {
  public:
    enum class Type {
      PROGRAM,
      BLOCK,
      EXPRESSION,
      FUNCTION_DECLARATION,
      VARIABLE_DECLARATION,
      CONSTANT_DECLARATION,
      FIELD_DECLARATION,
      STRUCT_DECLARATION,
      IF_STATEMENT,
    };

  protected:
    Type type;
    std::vector<std::unique_ptr<Statement>> children;
    static const std::map<Type, std::string> TYPE_NAME_MAPPING;

  public:  
    Statement();

    void add_child(std::unique_ptr<Statement> child);
  
    static PeekPtr<Statement> handle_keyword(const std::vector<Token> &tokens, size_t index);

    virtual void print(size_t indent = 0) const;  
};

class Block : public Statement {
  public:
    Block();

    static PeekPtr<Block> build(const std::vector<Token> &tokens, size_t index);

    void print(size_t indent = 0) const override;
};