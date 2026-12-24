#pragma once

#include "Binary.h"
#include "Instruction.h"

namespace Binary {
class Not : public Instruction {
  public:
  const static char TypeName = 13;
  Not(Binary* binary);
  ~Not();
  Mem resolve(const Closure& closure) const;

  private:
  const Instruction* subject;
};
}
