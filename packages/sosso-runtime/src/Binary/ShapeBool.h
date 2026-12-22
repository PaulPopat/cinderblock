#pragma once

#include "Instruction.h"
#include "Shape.h"

namespace Binary {
class ShapeBool : public Shape {
  public:
  const static char TypeName = 1;
  ShapeBool(const char* binary, int offset);

  const int get_end() const;
  const bool matches(const Variable& subject) const;

  private:
  int end;
};
}
