#pragma once

#include "Variable.h"
#include <string>

namespace Storage {
class VariablePrimitiveString : public Variable {
  public:
  const static char TypeName = 6;
  VariablePrimitiveString(char* value);
  ~VariablePrimitiveString();

  bool is_string() const;

  std::string get_string() const;
  const Variable* operate_add(const Variable* right) const;
  const Variable* operate_in(const Variable* right) const;
  const Variable* operate_equals(const Variable* right) const;
  const Variable* operate_not_equals(const Variable* right) const;

  private:
  char* value;
};
}
