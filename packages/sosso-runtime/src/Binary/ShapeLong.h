#pragma once

#include "Binary.h"
#include "Shape.h"

namespace Binary {
class ShapeLong : public Shape {
  public:
  const static char TypeName = 6;
  ShapeLong(Binary& binary);

  const bool matches(const Variable& subject) const;
};
}
