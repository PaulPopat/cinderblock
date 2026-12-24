#pragma once

#include "Binary.h"
#include "Instruction.h"

namespace Binary {
class LiteralNull : public Instruction {
  public:
  const static char TypeName = 11;
  LiteralNull(Binary* binary);

  Mem resolve(const Closure& closure) const;

  private:
};
}
