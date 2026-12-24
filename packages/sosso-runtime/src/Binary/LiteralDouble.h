#pragma once

#include "Binary.h"
#include "Instruction.h"

namespace Binary {
class LiteralDouble : public Instruction {
  public:
  const static char TypeName = 7;
  LiteralDouble(Binary* binary);

  Mem resolve(const Closure& closure) const;

  private:
  double value;
};
}
