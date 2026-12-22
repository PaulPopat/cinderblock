#pragma once

#include "Instruction.h"

namespace Binary {
class LiteralInt : public Instruction {
  public:
  const static char TypeName = 9;
  LiteralInt(Binary& binary);

  Variable resolve(const Closure& closure) const;

  private:
  int value;
};
}
