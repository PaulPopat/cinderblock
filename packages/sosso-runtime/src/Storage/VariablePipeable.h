#pragma once

#include "Variable.h"
#include "Mem.h"

namespace Storage {
class VariablePipeable : public Variable {
  public:
  const static char TypeName = 1;
  VariablePipeable(std::function<const Variable*(const Variable*)> implementation, bool no_args);
  VariablePipeable(val value);

  bool is_pipeable() const;
  bool get_no_args() const;
  val raw() const;
  const Variable* operate_invoke(const Variable* left) const;

  private:
  std::function<const Variable*(const Variable*)> implementation;
  std::function<Mem(const Mem&)> exportable;
  bool no_args;
};
}
