#pragma once

#include "Binary.h"
#include "Shape.h"
#include <vector>

namespace Binary {

class ShapeUnion : public Shape {
  public:
  const static char TypeName = 12;
  ShapeUnion(Binary& binary);

  const bool matches(const Variable& subject) const;

  private:
  std::vector<Shape> possible;
};
}
