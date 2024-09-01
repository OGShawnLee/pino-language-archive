#pragma once

#include "Common.h"
#include "Expression.h"

Expression::Expression() {
  type = Type::EXPRESSION;
}

PeekPtr<Expression> Expression::build(const std::vector<Token> &tokens, size_t index) {
  Token token = tokens[index];
  PeekPtr<Expression> element;

  Token::Type type = token.get_type();
  element.value->variant = type == Token::Type::IDENTIFIER ? Variant::IDENTIFIER : Variant::LITERAL;
  element.index = index;
  element.value->value = token.get_value();

  return element;
}

void Expression::print(size_t indent) const {
  std::string indentation(indent, ' ');
  println(indentation + "Expression {");
  println(indentation + "  variant: " + (variant == Variant::IDENTIFIER ? "Identifier" : "Literal"));
  println(indentation + "  value: " + value);
  println(indentation + "}");
}