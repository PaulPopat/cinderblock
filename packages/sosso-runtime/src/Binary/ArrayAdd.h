#pragma once

#include "Instruction.h"
#include "LiteralString.h"

namespace Binary {
class ArrayAdd : public Instruction {
  public:
  const static char TypeName = 2;
  ArrayAdd(Binary& binary);
  Variable resolve(const Closure& closure) const;

  private:
  Instruction left;
  Instruction right;
};
}
