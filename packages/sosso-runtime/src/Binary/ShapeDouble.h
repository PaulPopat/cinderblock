#pragma once

#include "Binary.h"
#include "Shape.h"

namespace Binary {
class ShapeDouble : public Shape {
  public:
  const static char TypeName = 3;
  ShapeDouble(Binary& binary);

  const bool matches(const Variable& subject) const;
};
}
