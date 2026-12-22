#pragma once

#include "Instruction.h"

namespace Binary {
class LiteralBool : public Instruction {
  public:
  const static char TypeName = 5;
  LiteralBool(Binary& binary);

  Variable resolve(const Closure& closure) const;

  private:
  bool value;
};
}
