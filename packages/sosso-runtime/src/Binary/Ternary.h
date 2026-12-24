#pragma once

#include "Binary.h"
#include "Instruction.h"

namespace Binary {
class Ternary : public Instruction {
  public:
  const static char TypeName = 16;
  Ternary(Binary* binary);
  ~Ternary();
  Mem resolve(const Closure& closure) const;

  private:
  const Instruction* predicate;
  const Instruction* positive;
  const Instruction* negative;
};
}
