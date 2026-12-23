#pragma once

#include "Mem.h"
#include <map>
#include <string>

namespace Storage {
class Frame {
  public:
  static Frame From(val data);

  Frame();
  Mem search(std::string name) const;
  void add_variable(std::string name, Mem value);
  void merge(const Frame& input);

  val raw() const;

  private:
  std::map<std::string, Mem> data;
};
}
