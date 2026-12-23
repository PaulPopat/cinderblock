#pragma once

#include "Binary.h"
#include "Instruction.h"

namespace Binary {
class LiteralBool : public Instruction {
  public:
  const static char TypeName = 5;
  LiteralBool(Binary& binary);

  Mem resolve(const Closure& closure) const;

  private:
  bool value;
};
}
