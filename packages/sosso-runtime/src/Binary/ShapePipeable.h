#pragma once

#include "Binary.h"
#include "Instruction.h"
#include "Shape.h"
#include "ShapeArg.h"
#include <vector>

namespace Binary {
class ShapePipeable : public Shape {
  public:
  const static char TypeName = 8;
  ShapePipeable(Binary* binary);
  ~ShapePipeable();

  const bool matches(const Mem& subject) const;

  private:
  std::vector<const ShapeArg*> args;
  const Shape* returns;
};
}
