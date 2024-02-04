#ifndef REPL_H
#define REPL_H

#include "lexer.h"
#include "parser.h"
#include "utils.h"

void run_repl() {
  println("Welcome to the Sigma Programming Language!");
  println("Sigma REPL v0.1.0");
  println("Type in Sigma code and press enter to lex it.");
  println("Type in exit!() to end the program");
  println("Type in file!() to lex main.sg");

  do {
    std::string input = get_string(">>> ");
    if (input == "exit!()") break;
    if (input == "file!()") {
      std::vector<Token> stream = Lexer::lex_file("main.sg");
      for (Token token : stream) {
        token.print();
      }

      println();
      println("Parser Output:");
      Statement statement = Parser::parse(stream);
      statement.print();

      continue;
    } 

    std::vector<Token> stream = Lexer::lex(input);
    for (Token token : stream) {
      token.print();
    }

    println();
    println("Parser Output:");
    Statement statement = Parser::parse(stream);
    statement.print();
      
  } while (true);
}

#endif
