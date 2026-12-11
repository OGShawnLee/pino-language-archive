#pragma once

#include "Common.h"
#include "Conditional.h"
#include "Expression.h"

If::If() {
  type = Type::IF_STATEMENT;
}

PeekPtr<If> If::build(const std::vector<Token> &tokens, size_t index) {
  PeekPtr<Expression> expression = Expression::build(tokens, index + 1);
  PeekPtr<Block> block = Block::build(tokens, expression.index);
  PeekPtr<If> if_statement;

  if_statement.value->condition = std::move(expression.value);
  if_statement.value->body = std::move(block.value);
  if_statement.index = block.index;

  return if_statement;
}

void If::print(size_t indent) const {
  std::string indentation(indent, ' ');
  println(indentation + "If Statement {");
  println(indentation + "  condition: {");
  condition->print(indent + 4);
  println(indentation + "  }");
  body->print(indent + 2);
  println(indentation + "}");
}