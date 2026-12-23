#pragma once

#include "Variable.h"

namespace Storage {
class VariablePrimitiveNull : public Variable {
  public:
  const static char TypeName = 5;
  VariablePrimitiveNull();
  VariablePrimitiveNull(val value);

  bool is_null() const;
  val raw() const;

  const Variable* operate_equals(const Variable* right) const;
  const Variable* operate_not_equals(const Variable* right) const;
  std::map<std::string, const Variable*> get_struct() const;
};
}
