#pragma once

#include "Binary.h"
#include "Shape.h"

namespace Binary {
class ShapeChar : public Shape {
  public:
  const static char TypeName = 2;
  ShapeChar(Binary& binary);

  const bool matches(const Variable& subject) const;
};
}
