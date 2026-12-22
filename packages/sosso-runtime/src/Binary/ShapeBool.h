#pragma once

#include "Instruction.h"
#include "Shape.h"

namespace Binary {
class ShapeBool : public Shape {
  public:
  const static char TypeName = 1;
  ShapeBool(Binary& binary);

  const bool matches(const Variable& subject) const;
};
}
