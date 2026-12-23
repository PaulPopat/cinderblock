#pragma once

#include "Variable.h"

namespace Storage {
class VariablePrimitiveBool : public Variable {
  public:
  const static char TypeName = 2;
  VariablePrimitiveBool(bool value);
  VariablePrimitiveBool(val value);

  bool is_bool() const;
  bool get_bool() const;
  val raw() const;

  const Variable* operate_and(const Variable* right) const;
  const Variable* operate_equals(const Variable* right) const;
  const Variable* operate_not_equals(const Variable* right) const;
  const Variable* operate_or(const Variable* right) const;

  private:
  bool value;
};
}
