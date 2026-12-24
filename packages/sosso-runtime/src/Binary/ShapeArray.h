#pragma once

#include "Binary.h"
#include "Shape.h"

namespace Binary {
class ShapeArray : public Shape {
  public:
  const static char TypeName = 0;
  ShapeArray(Binary* binary);
  ~ShapeArray();

  const bool matches(const Mem& subject) const;

  private:
  const Shape* value;
};
}
