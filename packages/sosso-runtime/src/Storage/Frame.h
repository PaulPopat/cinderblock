#pragma once

#include "Variable.h"
#include <map>
#include <string>

namespace Storage {
class Frame {
  public:
  static Frame From(val data);

  Frame();
  const Variable* search(std::string name) const;
  void add_variable(std::string name, const Variable& value);
  void merge(const Frame input);

  val raw() const;

  private:
  std::map<std::string, Variable> data;
};
}
