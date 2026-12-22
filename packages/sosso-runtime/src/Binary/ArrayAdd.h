#pragma once

#include "Instruction.h"
#include "LiteralString.h"

namespace Binary {
class ArrayAdd : public Instruction {
  public:
  const static char TypeName = 2;
  ArrayAdd(const char* binary, int offset);
  int get_end() const;
  Variable resolve(const Closure& closure) const;

  private:
  Instruction left;
  Instruction right;
  int end;
};
}
