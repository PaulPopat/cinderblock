#pragma once

#include "Binary/Shape.h"
#include "Binary/ShapeArg.h"
#include "Variable.h"

namespace Storage {
class VariablePipeable : public Variable {
  public:
  const static char TypeName = 1;
  VariablePipeable(
    std::function<std::shared_ptr<const Variable>(std::shared_ptr<const Variable>)> implementation,
    bool no_args
  );

  bool is_pipeable() const;
  bool get_no_args() const;
  std::shared_ptr<const Variable> operate_invoke(std::shared_ptr<const Variable> left) const;
  std::string serialise() const;

  private:
  std::function<std::shared_ptr<const Variable>(std::shared_ptr<const Variable>)> implementation;
  bool no_args;
};
}
