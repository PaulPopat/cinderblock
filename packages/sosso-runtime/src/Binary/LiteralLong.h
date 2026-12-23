#pragma once

#include "Binary.h"
#include "Instruction.h"

namespace Binary {
class LiteralLong : public Instruction {
  public:
  const static char TypeName = 10;
  LiteralLong(Binary& binary);

  Mem resolve(const Closure& closure) const;

  private:
  long long value;
};
}
