#pragma once

#include "Common.h"
#include "Expression.h"

Expression::Expression() {
  type = Type::EXPRESSION;
}

bool Expression::is_expression(const std::vector<Token> &stream, size_t index) {
  Token current = stream[index];
  Token next = peek<Token>(stream, index).value;

  return current.get_type() == Token::Type::IDENTIFIER || current.get_type() == Token::Type::LITERAL || FunctionCall::is_function_call(stream, index);
}

PeekPtr<Expression> Expression::build(const std::vector<Token> &stream, size_t index) {
  Token current = stream[index];
  PeekPtr<Expression> element;
  
  if (FunctionCall::is_function_call(stream, index)) {
    PeekPtr<FunctionCall> function_call = FunctionCall::build(stream, index);

    element.value = std::move(function_call.value);
    element.index = function_call.index;

    return element;
  }

  Token::Type type = current.get_type();

  if (type == Token::Type::LITERAL) {

    if (current.has_children()) {
      for (const std::string injection : current.get_children()) {
        std::unique_ptr<Expression> identifier = std::make_unique<Expression>();
        identifier->value = injection;
        identifier->variant = Variant::IDENTIFIER;
        element.value->children.push_back(std::move(identifier));
      }
    }

    element.value->variant = Variant::LITERAL;
  } else {
    element.value->variant = Variant::IDENTIFIER;
  }

  element.index = index;
  element.value->value = current.get_value();

  return element;
}

void Expression::print(size_t indent) const {
  std::string indentation(indent, ' ');
  println(indentation + "Expression {");
  println(indentation + "  variant: " + (variant == Variant::IDENTIFIER ? "Identifier" : "Literal"));
  println(indentation + "  value: " + value);

  if (children.size() > 0) {
    println(indentation + "  children: [");

    for (const auto &child : children) {
      child->print(indent + 4);
    }

    println(indentation + "  ]");
  }

  println(indentation + "}");
}

FunctionCall::FunctionCall() {
  variant = Variant::FUNCTION_CALL;
}

bool FunctionCall::is_function_call(const std::vector<Token> &tokens, size_t index) {
  Token current = tokens[index];

  return current.get_type() == Token::Type::IDENTIFIER && is_next<Token>(tokens, index, [](const Token &token) {
    return token.is_given_marker(Token::Marker::PARENTHESIS_OPEN);
  });
}

size_t FunctionCall::handle_arguments(const std::vector<Token> &tokens, size_t index) {
  Peek<Token> next = peek<Token>(tokens, index);

  if (next.value.is_given_marker(Token::Marker::PARENTHESIS_CLOSE)) {
    return next.index;
  }

  for (size_t i = index + 1; i < tokens.size(); i++) {
    Token current = tokens[i];

    if (current.is_given_marker(Token::Marker::PARENTHESIS_CLOSE)) {
      return i;
    }

    if (current.is_given_marker(Token::Marker::COMMA)) {
      continue;
    }

    if (Expression::is_expression(tokens, i)) {
      PeekPtr<Expression> expression = Expression::build(tokens, i);

      arguments.push_back(std::move(expression.value));
      i = expression.index;
      continue;
    }

    throw std::runtime_error("Invalid Function Call");
  }

  throw std::runtime_error("Unterminated Function Call");
}

PeekPtr<FunctionCall> FunctionCall::build(const std::vector<Token> &tokens, size_t index) {
  Token name = tokens[index];
  Peek<Token> parenthesis_begin = peek<Token>(tokens, index, [](const Token &token) {
    return token.is_given_marker(Token::Marker::PARENTHESIS_OPEN);
  });
  PeekPtr<FunctionCall> element;

  element.value->value = name.get_value();
  element.index = element.value->handle_arguments(tokens, parenthesis_begin.index);

  return element;
}

void FunctionCall::print(size_t indent) const {
  std::string indentation(indent, ' ');
  println(indentation + "Function Call {");
  println(indentation + "  name: " + value);

  if (arguments.size() > 0) {
    println(indentation + "  arguments: [");

    for (const auto &argument : arguments) {
      argument->print(indent + 4);
    }

    println(indentation + "  ]");
  }

  println(indentation + "}");
}