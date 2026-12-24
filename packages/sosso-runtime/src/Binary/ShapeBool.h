#pragma once

#include "Binary.h"
#include "Instruction.h"
#include "Shape.h"

namespace Binary {
class ShapeBool : public Shape {
  public:
  const static char TypeName = 1;
  ShapeBool(Binary* binary);

  const bool matches(const Mem& subject) const;
};
}
