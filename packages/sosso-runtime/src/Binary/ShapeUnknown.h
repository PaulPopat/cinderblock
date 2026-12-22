#pragma once

#include "Shape.h"

namespace Binary {
class ShapeUnknown : public Shape {
  public:
  const static char TypeName = 11;
  ShapeUnknown(const char* binary, int offset);

  const int get_end() const;
  const bool matches(const Variable& subject) const;

  private:
  int end;
};
}
