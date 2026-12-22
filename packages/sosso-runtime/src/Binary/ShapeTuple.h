#pragma once

#include "LiteralString.h"
#include "Shape.h"
#include <map>

namespace Binary {
class ShapeTuple : public Shape {
  public:
  const static char TypeName = 10;
  ShapeTuple(const char* binary, int offset);

  const int get_end() const;
  const bool matches(const Variable& subject) const;

  private:
  std::map<std::string, Shape> values;
  int end;
};
}
