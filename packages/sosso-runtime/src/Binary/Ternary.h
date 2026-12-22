#pragma once

#include "Instruction.h"

namespace Binary {
class Ternary : public Instruction {
  public:
  const static char TypeName = 16;
  Ternary(const char* binary, int offset);
  int get_end() const;
  Variable resolve(const Closure& closure) const;

  private:
  Instruction predicate;
  Instruction positive;
  Instruction negative;
  int end;
};
}
