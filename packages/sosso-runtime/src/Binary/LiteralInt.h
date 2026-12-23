#pragma once

#include "Binary.h"
#include "Instruction.h"

namespace Binary {
class LiteralInt : public Instruction {
  public:
  const static char TypeName = 9;
  LiteralInt(Binary& binary);

  Mem resolve(const Closure& closure) const;

  private:
  int value;
};
}
