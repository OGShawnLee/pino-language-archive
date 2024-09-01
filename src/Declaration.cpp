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

Field::Field() {
  type = Type::FIELD_DECLARATION;
}

Field& Field::set_name(std::string name) {
  this->name = name;
  return *this;
}

Field& Field::set_typing(std::string typing) {
  this->typing = typing;
  return *this;
}

PeekPtr<Field> Field::build(const std::vector<Token> &tokens, size_t index) {
  Peek<Token> name = peek<Token>(tokens, index, [](const Token &token) {
    return token.is_given_type(Token::Type::IDENTIFIER);
  });
  Peek<Token> type = peek<Token>(tokens, name.index, [](const Token &token) {
    return token.is_given_type(Token::Type::IDENTIFIER);
  });
  PeekPtr<Field> element;

  element.value->set_name(name.value.get_value()).set_typing(type.value.get_value());
  element.index = type.index;
  
  return element;
}

void Field::print(size_t indent) const {
  std::string indentation(indent, ' ');
  println(indentation + "Field {");
  println(indentation + "  name: " + name);
  println(indentation + "  typing: " + typing);
  println(indentation + "}");
}

Struct::Struct() {
  type = Type::STRUCT_DECLARATION;
}

void Struct::set_name(std::string name) {
  this->name = name;
}

PeekPtr<Struct> Struct::build(const std::vector<Token> &tokens, size_t index) {
  PeekPtr<Struct> element;
  Peek<Token> name = peek<Token>(tokens, index, [](const Token &token) {
    return token.is_given_type(Token::Type::IDENTIFIER);
  });
  Peek<Token> brace_open = peek<Token>(tokens, name.index, [](const Token &token) {
    return token.is_given_marker(Token::Marker::CURLY_OPEN);
  });

  element.value->set_name(name.value.get_value());

  for (size_t i = brace_open.index + 1; i < tokens.size(); i++) {
    Token current = tokens[i];

    if (current.is_given_marker(Token::Marker::CURLY_CLOSE)) {
      element.index = i;
      return element;
    }
    
    if (current.is_given_marker(Token::Marker::COMMA)) {
      continue;
    }

    if (current.get_type() == Token::Type::IDENTIFIER) {
      PeekPtr<Field> field = Field::build(tokens, i - 1);
      element.value->fields.push_back(std::move(field.value));
      i = field.index;
      continue;
    } 

    std::runtime_error("Invalid Struct Field");
  }

  throw std::runtime_error("Unterminated Struct Declaration");  
}

void Struct::print(size_t indent) const {
  std::string indentation(indent, ' ');
  println(indentation + "Struct {");
  println(indentation + "  name: " + name);
  println(indentation + "  fields: [");

  for (const std::unique_ptr<Field> &field : fields) {
    field->print(indent + 4);
  }

  println(indentation + "  ]");
  println(indentation + "}");
}

Function::Function() {
  type = Type::FUNCTION_DECLARATION;
}

void Function::set_name(std::string name) {
  this->name = name;
}

PeekPtrVector<Field> Function::parse_parameters(const std::vector<Token> &tokens, size_t index) {
  PeekPtrVector<Field> parameters;

  for (size_t i = index + 1; i < tokens.size(); i++) {
    Token current = tokens[i];

    if (current.is_given_marker(Token::Marker::PARENTHESIS_CLOSE)) {
      parameters.index = i;
      return parameters;
    }

    if (current.is_given_marker(Token::Marker::COMMA)) {
      continue;
    }

    if (current.get_type() == Token::Type::IDENTIFIER) {
      PeekPtr<Field> parameter = Field::build(tokens, i - 1);
      parameters.value.push_back(std::move(parameter.value));
      i = parameter.index;
      continue;
    }

    std::runtime_error("Invalid Function Field");
  }

  throw std::runtime_error("Unterminated Function Declaration");
}

PeekPtr<Function> Function::build(const std::vector<Token> &tokens, size_t index) {
  PeekPtr<Function> element;
  Peek<Token> name = peek<Token>(tokens, index, [](const Token &token) {
    return token.is_given_type(Token::Type::IDENTIFIER);
  });
  Peek<Token> next = peek<Token>(tokens, name.index);

  element.value->set_name(name.value.get_value());
  element.index = next.index;

  if (next.value.is_given_marker(Token::Marker::CURLY_OPEN)) {
    Peek<Token> brace_close = peek<Token>(tokens, next.index, [](const Token &token) {
      return token.is_given_marker(Token::Marker::CURLY_CLOSE);
    });

    element.index = brace_close.index;
    return element;
  }

  if (next.value.is_given_marker(Token::Marker::PARENTHESIS_OPEN)) {
    PeekPtrVector<Field> parameters = parse_parameters(tokens, element.index);

    if (parameters.value.size() == 0) {
      printf("  -- Format: Function '%s' has no parameters, consider removing parenthesis.\n", element.value->name.c_str());
    }

    element.index = parameters.index;
    element.value->parameters = std::move(parameters.value);
  }

  Peek<Token> brace_open = peek<Token>(tokens, element.index, [](const Token &token) {
    return token.is_given_marker(Token::Marker::CURLY_OPEN);
  });
  Peek<Token> brace_close = peek<Token>(tokens, brace_open.index, [](const Token &token) {
    return token.is_given_marker(Token::Marker::CURLY_CLOSE);
  });

  element.index = brace_close.index;

  return element;
}

void Function::print(size_t indent) const {
  std::string indentation(indent, ' ');
  println(indentation + "Function {");
  println(indentation + "  name: " + name);

  if (parameters.size() > 0) {
    println(indentation + "  parameters: [");

    for (const std::unique_ptr<Field> &parameter : parameters) {
      parameter->print(indent + 4);
    }

    println(indentation + "  ]");
  }

  println(indentation + "}");
}