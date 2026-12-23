#pragma once

#include "Binary.h"
#include "Shape.h"

namespace Binary {
class ShapeUnknown : public Shape {
  public:
  const static char TypeName = 11;
  ShapeUnknown(Binary& binary);

  const bool matches(const Mem& subject) const;
};
}
