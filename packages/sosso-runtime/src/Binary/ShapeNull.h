#pragma once

#include "Binary.h"
#include "Shape.h"

namespace Binary {
class ShapeNull : public Shape {
  public:
  const static char TypeName = 7;
  ShapeNull(Binary& binary);

  const bool matches(const Variable& subject) const;
};
}
