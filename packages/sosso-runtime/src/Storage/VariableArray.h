#pragma once

#include "Mem.h"
#include "Variable.h"
#include <vector>

namespace Storage {
class VariableArray : public Variable {
  public:
  const static char TypeName = 0;
  VariableArray(const std::vector<Mem>& values);
  VariableArray(val value);

  val raw() const;
  std::vector<const Variable*> get_array() const;
  bool is_array() const;

  private:
  std::vector<Mem> values;
};
}
