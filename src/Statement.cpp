#pragma once

#include "Statement.h"
#include "Declaration.cpp"
#include "Conditional.cpp"

class Variable;

const std::map<Statement::Type, std::string> Statement::TYPE_NAME_MAPPING = {
  {Statement::Type::PROGRAM, "Program"},
  {Statement::Type::EXPRESSION, "Expression"},
  {Statement::Type::CONSTANT_DECLARATION, "Constant Declaration"},
  {Statement::Type::VARIABLE_DECLARATION, "Variable Declaration"},
};

Statement::Statement() {
  type = Type::PROGRAM;
}

void Statement::add_child(std::unique_ptr<Statement> child) {
  children.push_back(std::move(child));
}

PeekPtr<Statement> Statement::handle_keyword(const std::vector<Token> &tokens, size_t index) {  
  Token::Keyword keyword = tokens[index].get_keyword();
  PeekPtr<Statement> statement;
;
  switch (keyword) {
    case Token::Keyword::FUNCTION: {
      PeekPtr<Function> declaration = Function::build(tokens, index);
      statement.index = declaration.index;
      statement.value = std::move(declaration.value);
      return statement;
    }
    case Token::Keyword::CONSTANT: {
      PeekPtr<Constant> declaration = Constant::build(tokens, index);
      statement.index = declaration.index;
      statement.value = std::move(declaration.value);
      return statement;
    }
    case Token::Keyword::IF: {
      println("If Statement");
      PeekPtr<If> conditional = If::build(tokens, index);
      statement.index = conditional.index;
      statement.value = std::move(conditional.value);
      return statement;
    }
    case Token::Keyword::VARIABLE: {
      PeekPtr<Variable> declaration = Variable::build(tokens, index);
      statement.index = declaration.index;
      statement.value = std::move(declaration.value);
      return statement;
    }
    case Token::Keyword::STRUCT: {
      PeekPtr<Struct> declaration = Struct::build(tokens, index);
      statement.index = declaration.index;
      statement.value = std::move(declaration.value);
      return statement;
    }
  }

  return statement;
}

void Statement::print(size_t indent) const {
  std::string indentation(indent, ' ');
  println(indentation + TYPE_NAME_MAPPING.at(type) + " {");
  
  if (children.size() > 0) {
    println(indentation + "  children: [");
    for (const std::unique_ptr<Statement> &child : children) {
      child->print(indent + 4);
    }
    println(indentation + "  ]");
  }

  println(indentation + "}");
}

Block::Block() {
  type = Type::BLOCK;
}

PeekPtr<Block> Block::build(const std::vector<Token> &tokens, size_t index) {
  PeekPtr<Block> block;
  Peek<Token> brace_begin = peek<Token>(tokens, index, [](Token token) {
    return token.is_given_marker(Token::Marker::CURLY_OPEN);
  });

  for (size_t i = index + 1; i < tokens.size(); i++) {
    Token token = tokens[i];

    if (token.is_given_marker(Token::Marker::CURLY_CLOSE)) {
      block.index = i;
      return block;
    }

    switch (token.get_type()) {
      case Token::Type::KEYWORD: {
        PeekPtr<Statement> node = Statement::handle_keyword(tokens, i);
        block.value->add_child(std::move(node.value));
        i = node.index;
      } break;
      case Token::Type::LITERAL:
      case Token::Type::IDENTIFIER: {
        PeekPtr<Expression> node = Expression::build(tokens, i);
        block.value->add_child(std::move(node.value));
        i = node.index;
      } break;
      default:
        println("Unhandled Token Type");
        break;
    }
  }

  throw std::runtime_error("Unterminated Block");
}

void Block::print(size_t indent) const {

  if (children.size() == 0) return;

  std::string indentation(indent, ' ');
  println(indentation + "Block {");

  if (children.size() > 0) {
    println(indentation + "  children: [");
    for (const std::unique_ptr<Statement> &child : children) {
      child->print(indent + 4);
    }
    println(indentation + "  ]");
  }

  println(indentation + "}");
}