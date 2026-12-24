#pragma once

#include "Binary.h"
#include "Instruction.h"

namespace Binary {
class LiteralFloat : public Instruction {
  public:
  const static char TypeName = 8;
  LiteralFloat(Binary* binary);

  Mem resolve(const Closure& closure) const;

  private:
  float value;
};
}
