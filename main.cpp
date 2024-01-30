#include "lexer.h"
#include "utils.h"

int main() {
  println("Welcome to the Sigma Programming Language!");
  println("Sigma REPL v0.0.1");
  println("Type in Sigma code and press enter to lex it.");
  println("Type in exit!() to end the program");
  println("Type in file!() to lex main.sg");

  do {
    std::string input = get_string(">>> ");
    if (input == "exit!()") break;
    if (input == "file!()") {
      each_line("main.sg", [](std::string line) {
        std::vector<Token> stream = Lexer::lex(line);
        for (Token token : stream) {
          token.print();
        }
      });

      continue;
    } 

    std::vector<Token> stream = Lexer::lex(input);
    for (Token token : stream) {
      token.print();
    }
      
  } while (true);

  return 0;
}