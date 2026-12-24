#pragma once

#include "Binary.h"
#include "Shape.h"
#include <vector>

namespace Binary {

class ShapeUnion : public Shape {
  public:
  const static char TypeName = 12;
  ShapeUnion(Binary* binary);
  ~ShapeUnion();

  const bool matches(const Mem& subject) const;

  private:
  std::vector<const Shape*> possible;
};
}
