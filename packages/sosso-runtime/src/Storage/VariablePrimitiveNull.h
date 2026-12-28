#pragma once

#include "Variable.h"

namespace Storage {
class VariablePrimitiveNull : public Variable {
  public:
  const static char TypeName = 5;
  VariablePrimitiveNull();

  std::string serialise() const;
  bool is_null() const;

  std::shared_ptr<const Variable> operate_equals(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_not_equals(std::shared_ptr<const Variable> right) const;
  std::map<std::string, std::shared_ptr<const Variable>> get_struct() const;
};
}
