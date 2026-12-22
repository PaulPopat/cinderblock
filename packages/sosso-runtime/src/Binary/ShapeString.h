#pragma once

#include "Binary.h"
#include "Shape.h"

namespace Binary {
class ShapeString : public Shape {
  public:
  const static char TypeName = 9;
  ShapeString(Binary& binary);

  const bool matches(const Variable& subject) const;
};
}
