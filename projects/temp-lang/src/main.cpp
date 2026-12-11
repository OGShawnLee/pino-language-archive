#include "Lexer.h"
#include <stdio.h>

int main() {
  std::vector<Token> tokens = Lexer::tokenize_file("main.pino");
  for (Token token : tokens) token.print();
  return 0;
}