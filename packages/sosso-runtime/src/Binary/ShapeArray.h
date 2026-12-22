#pragma once

#include "Instruction.h"
#include "Shape.h"

namespace Binary {
class ShapeArray : public Shape {
  public:
  const static char TypeName = 0;
  ShapeArray(Binary& binary);

  const bool matches(const Variable& subject) const;

  private:
  Shape value;
};
}
