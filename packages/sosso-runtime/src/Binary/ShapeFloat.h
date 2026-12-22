#pragma once

#include "Binary.h"
#include "Shape.h"

namespace Binary {
class ShapeFloat : public Shape {
  public:
  const static char TypeName = 4;
  ShapeFloat(Binary& binary);

  const bool matches(const Variable& subject) const;
};
}
