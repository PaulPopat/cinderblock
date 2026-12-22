#pragma once

#include "Instruction.h"

namespace Binary {
class LiteralChar : public Instruction {
  public:
  const static char TypeName = 6;
  LiteralChar(Binary& binary);

  Variable resolve(const Closure& closure) const;

  private:
  char value;
};
}
