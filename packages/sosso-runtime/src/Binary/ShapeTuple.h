#pragma once

#include "Binary.h"
#include "Shape.h"
#include <map>

namespace Binary {
class ShapeTuple : public Shape {
  public:
  const static char TypeName = 10;
  ShapeTuple(Binary& binary);

  const bool matches(const Variable& subject) const;

  private:
  std::map<std::string, Shape> values;
};
}
