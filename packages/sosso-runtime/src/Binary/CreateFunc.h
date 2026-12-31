#pragma once

#include "Binary.h"
#include "Instruction.h"
#include "Shape.h"
#include "ShapeArg.h"
#include "Storage/Closure.h"
#include <vector>

using namespace Storage;

namespace Binary {
class CreateFunc {
  public:
  CreateFunc(Binary* binary);
  ~CreateFunc();

  std::string get_name() const;
  bool get_no_args() const;
  Mem exec(const Closure& closure, const Mem& args) const;

  private:
  char* name;
  bool no_args;
  std::vector<const Instruction*> sides;
  std::vector<const CreateFunc*> vars;
  const Instruction* returns;
  std::vector<const ShapeArg*> args_shape;
  const Shape* returns_shape;
};
}
