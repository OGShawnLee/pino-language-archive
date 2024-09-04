#pragma once

#include <functional>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

template <typename T>
struct Peek {
  T value;
  size_t index;
};

template <typename T>
struct PeekPtr {
  std::unique_ptr<T> value;
  size_t index;

  PeekPtr() {
    this->value = std::unique_ptr<T>(new T());
  }
};

template <typename T>
struct PeekPtrVector {
  std::vector<std::unique_ptr<T>> value;
  size_t index;

  PeekPtrVector() {
    this->value = std::vector<std::unique_ptr<T>>();
  }
};

void each_line(const std::string &file_path, std::function<void(const std::string &)> callback) {
  std::ifstream file(file_path);
  std::string line;

  while (std::getline(file, line)) {
    callback(line);
  }

  file.close();
}

template <typename T>
bool is_next(
  const std::vector<T> &collection, 
  const size_t &index, 
  const std::function<bool(const T&)> predicate
) {
  if (index + 1 >= collection.size()) {
    return false;
  }

  return predicate(collection[index + 1]);
}

bool is_next(
  const std::string &line,
  const size_t &index,
  const std::function<bool(const char&)> predicate
) {
  if (index + 1 >= line.size()) {
    return false;
  }

  return predicate(line[index + 1]);
}

template <typename T>
Peek<T> peek(
  const std::vector<T> &collection, 
  const size_t &index
) {
  if (index + 1 >= collection.size()) {
    throw std::runtime_error("Unterminated Statement");
  }

  return { collection[index + 1], index + 1 };
}

template <typename T>
Peek<T> peek(
  const std::vector<T> &collection, 
  const size_t &index,
  const std::function<bool(const T&)> predicate
) {
  if (index + 1 >= collection.size()) {
    throw std::runtime_error("Unterminated Statement");
  }

  if (predicate(collection[index + 1])) {
    return { collection[index + 1], index + 1 };
  }

  throw std::runtime_error("Invalid Statement");
}

void println(const std::string &str) {
  std::cout << str << std::endl;
}