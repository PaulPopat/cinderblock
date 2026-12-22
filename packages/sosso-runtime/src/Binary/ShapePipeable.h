#pragma once

#include "Instruction.h"
#include "Shape.h"
#include "ShapeArg.h"
#include <vector>

namespace Binary {
class ShapePipeable : public Shape {
  public:
  const static char TypeName = 8;
  ShapePipeable(Binary& binary);

  const bool matches(const Variable& subject) const;

  private:
  std::vector<ShapeArg> args;
  Shape returns;
};
}
