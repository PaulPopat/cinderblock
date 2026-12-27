#pragma once

#include "Binary.h"
#include "Shape.h"

namespace Binary {
class ShapeLiteralString : public Shape {
  public:
  const static char TypeName = 13;
  ShapeLiteralString(Binary* binary);
  ~ShapeLiteralString();

  const bool matches(const Mem& subject) const;

  private:
  char* value;
};
}
