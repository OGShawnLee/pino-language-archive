#ifndef TYPES_H
#define TYPES_H

#include <memory>
#include <vector>

template <typename T>
struct Result {
  T value;
  size_t index_end;
};

template <typename T>
struct ResultPtr {
  std::unique_ptr<T> ptr;
  size_t index_end;

  ResultPtr() {
    this->ptr = std::make_unique<T>();
    this->index_end = 0;
  }
};

template <typename T>
struct ResultStream {
  std::vector<T> stream;
  size_t index_end;
};

#endif