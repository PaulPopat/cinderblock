#pragma once

#include "Instruction.h"
#include "Shape.h"
#include "ShapeArg.h"
#include <vector>

namespace Binary {
class ShapePipeable : public Shape {
  public:
  const static char TypeName = 8;
  ShapePipeable(const char* binary, int offset);

  const int get_end() const;
  const bool matches(const Variable& subject) const;

  private:
  std::vector<ShapeArg> args;
  Shape returns;
  int end;
};
}
