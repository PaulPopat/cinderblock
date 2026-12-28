#pragma once

#include "Mem.h"
#include "Variable.h"
#include <vector>

namespace Storage {
class VariableArray : public Variable {
  public:
  const static char TypeName = 0;
  VariableArray(const std::vector<Mem>& values);
  std::vector<std::shared_ptr<const Variable>> get_array() const;
  bool is_array() const;
  std::string serialise() const;

  private:
  std::vector<Mem> values;
};
}
