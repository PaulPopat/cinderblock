#pragma once

#include "Instruction.h"

namespace Binary {
class Ternary : public Instruction {
  public:
  const static char TypeName = 16;
  Ternary(Binary& binary);
  Variable resolve(const Closure& closure) const;

  private:
  Instruction predicate;
  Instruction positive;
  Instruction negative;
};
}
