#pragma once

#include "Variable.h"

namespace Storage {
class VariablePrimitiveBool : public Variable {
  public:
  const static char TypeName = 2;
  VariablePrimitiveBool(bool value);

  bool is_bool() const;
  bool get_bool() const;
  std::string serialise() const;

  std::shared_ptr<const Variable> operate_and(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_equals(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_not_equals(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_or(std::shared_ptr<const Variable> right) const;

  private:
  bool value;
};
}
