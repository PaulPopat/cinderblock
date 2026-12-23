#pragma once

#include "Binary.h"
#include "Instruction.h"

namespace Binary {
class LiteralChar : public Instruction {
  public:
  const static char TypeName = 6;
  LiteralChar(Binary& binary);

  Mem resolve(const Closure& closure) const;

  private:
  char value;
};
}
