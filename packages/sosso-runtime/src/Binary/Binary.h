#pragma once

#include <functional>
#include <map>
#include <vector>

namespace Binary {
class Binary {
  public:
  Binary(const char* data);

  template <typename T>
  T* read()
  {
    auto offset = this->offset;
    this->offset += sizeof(T);
    return (T*)(this->data + offset);
  }

  template <typename T>
  std::vector<T> read_array(std::function<T(Binary* binary)> mapper)
  {
    auto length = this->read<unsigned int>();
    std::vector<T> result;

    for (unsigned int i = 0; i < *length; i++) {
      auto next = mapper(this);
      result.push_back(next);
    }

    return result;
  }

  template <typename T>
  std::map<std::string, T> read_map(std::function<T(Binary* binary)> mapper)
  {
    auto length = *this->read<unsigned int>();
    std::map<std::string, T> result;
    for (unsigned int i = 0; i < length; i++) {
      auto string_length = *this->read<unsigned int>();
      std::string key = "";
      for (unsigned int i = 0; i < string_length; i++) {
        key += *this->read<char>();
      }

      auto next = mapper(this);
      result[key] = next;
    }

    return result;
  }

  char* read_c_string();

  private:
  const char* data;
  unsigned long long offset;
};
}
