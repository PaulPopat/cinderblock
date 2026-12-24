#pragma once

#include "Binary.h"
#include "Shape.h"
#include <map>

namespace Binary {
class ShapeTuple : public Shape {
  public:
  const static char TypeName = 10;
  ShapeTuple(Binary* binary);
  ~ShapeTuple();

  const bool matches(const Mem& subject) const;

  private:
  std::map<std::string, const Shape*> values;
};
}
