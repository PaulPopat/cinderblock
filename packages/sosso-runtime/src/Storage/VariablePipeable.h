#pragma once

#include "Variable.h"

namespace Storage {
class VariablePipeable : public Variable {
  public:
  const static char TypeName = 1;
  VariablePipeable(std::function<const Variable*(const Variable*)> implementation, bool no_args);

  bool is_pipeable() const;
  bool get_no_args() const;
  const Variable* operate_invoke(const Variable* left) const;

  private:
  std::function<const Variable*(const Variable*)> implementation;
  bool no_args;
};
}
