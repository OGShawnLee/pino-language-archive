#include "Parser.h"
#include <stdio.h>

int main(int argc, char *argv[]) {
  if (argc > 1) {
    std::string command = std::string(argv[1]);

    if (command == "h" || command == "help") {
      println("Usage: [command]");
      println("Commands:");
      println("  h or help: Display this help message");
      println("  lex [file]: Display the tokens of a .pino file");
      println("  lex <empty>: Display the tokens of main.pino");
      println("  repl: Start the Pino repl");
      println("  [file]: Run the Pino program in the specified .pino file");
      println(" <empty>: Run the Pino program in main.pino");
      return 0;
    }

    if (command == "lex") {
      if (argc == 2) {
        std::vector<Token> tokens = Lexer::tokenize_file("main.pino");
        for (Token &token : tokens) {
          token.print();
        }
        return 0;
      }

      if (argc == 3) {
        std::string file = std::string(argv[2]);
        std::vector<Token> tokens = Lexer::tokenize_file(file);
        for (Token &token : tokens) {
          token.print();
        }
        return 0;
      }

      println("Invalid Arguments");
      return 1;
    }

    if (command == "repl") {
      println("Welcome to the Pino repl!");
      println("Type 'exit' to stop");

      while (true) {
        std::string line;
        std::cout << ">>> ";
        std::getline(std::cin, line);

        if (line == "exit") {
          break;
        }

        std::vector<std::unique_ptr<Statement>> program = Parser::parse_line(line);
        for (std::unique_ptr<Statement> &child : program) {
          child->print();
        }
      }

      return 0;
    } 
    
    if (command.find(".pino") == std::string::npos) {
      println("Invalid File Extension (Should be .pino)");
      return 1;
    }

    Statement program = Parser::parse_file(command);
    program.print();
    
    return 0;
  } 
    
  Statement program = Parser::parse_file("main.pino");
  program.print();

  return 0;
}