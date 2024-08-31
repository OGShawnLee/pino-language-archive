#pragma once

#include "Common.h"
#include "Declaration.h"

Constant::Constant() {
  type = Type::CONSTANT_DECLARATION;
}

void Constant::set_name(std::string name) {
  this->name = name;
}

PeekPtr<Constant> Constant::build(const std::vector<Token> &tokens, size_t index) {
  PeekPtr<Constant> element;
  Peek<Token> name = peek<Token>(tokens, index, [](const Token &token) {
    return token.get_type() == Token::Type::IDENTIFIER;
  });
  Peek<Token> assignment = peek<Token>(tokens, name.index, [](const Token &token) {
    return token.get_type() == Token::Type::OPERATOR && token.get_operator() == Token::Operator::ASSIGNMENT;
  });
  Peek<Token> value = peek<Token>(tokens, assignment.index, [](const Token &token) {
    Token::Type type = token.get_type();
    return type == Token::Type::IDENTIFIER || type == Token::Type::LITERAL;
  });

  element.index = value.index;
  element.value->name = name.value.get_value();
  element.value->value = value.value.get_value();

  return element;
}

void Constant::print(size_t indent) const {
  std::string indentation(indent, ' ');
  println(indentation + "Constant {");
  println(indentation + "  name: " + name);
  println(indentation + "  value: " + value);
  println(indentation + "}");
}

Variable::Variable() {
  type = Type::VARIABLE_DECLARATION;
}

void Variable::set_name(std::string name) {
  this->name = name;
}

PeekPtr<Variable> Variable::build(const std::vector<Token> &tokens, size_t index) {
  PeekPtr<Variable> element;
  Peek<Token> name = peek<Token>(tokens, index, [](const Token &token) {
    return token.get_type() == Token::Type::IDENTIFIER;
  });
  Peek<Token> assignment = peek<Token>(tokens, name.index, [](const Token &token) {
    return token.get_type() == Token::Type::OPERATOR && token.get_operator() == Token::Operator::ASSIGNMENT;
  });
  Peek<Token> value = peek<Token>(tokens, assignment.index, [](const Token &token) {
    Token::Type type = token.get_type();
    return type == Token::Type::IDENTIFIER || type == Token::Type::LITERAL;
  });

  element.index = value.index;
  element.value->name = name.value.get_value();
  element.value->value = value.value.get_value();

  return element;
}

void Variable::print(size_t indent) const {
  std::string indentation(indent, ' ');
  println(indentation + "Variable {");
  println(indentation + "  name: " + name);
  println(indentation + "  value: " + value);
  println(indentation + "}");
}