#include "Parser.h"
#include <stdio.h>

int main() {
  Statement program = Parser::parse_file("main.pino");
  program.print();
  return 0;
}