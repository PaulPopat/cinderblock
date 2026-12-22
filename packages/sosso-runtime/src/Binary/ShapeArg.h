#pragma once

#include "LiteralString.h"
#include "Shape.h"

namespace Binary {
class ShapeArg : public Shape {
  public:
  ShapeArg(Binary& binary);
  ~ShapeArg();

  const bool matches(const Variable& subject) const;

  private:
  char* name;
  const Shape type;
};
}
