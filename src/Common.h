#include <functional>
#include <fstream>
#include <iostream>
#include <string>

void each_line(const std::string &file_path, std::function<void(const std::string &)> callback) {
  std::ifstream file(file_path);
  std::string line;

  while (std::getline(file, line)) {
    callback(line);
  }

  file.close();
}

void println(const std::string &str) {
  std::cout << str << std::endl;
}