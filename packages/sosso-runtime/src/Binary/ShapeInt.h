#pragma once

#include "Binary.h"
#include "Shape.h"

namespace Binary {
class ShapeInt : public Shape {
  public:
  const static char TypeName = 5;
  ShapeInt(Binary& binary);

  const bool matches(const Variable& subject) const;
};
}
