#pragma once

#include "Instruction.h"

namespace Binary {
class LiteralNull : public Instruction {
  public:
  const static char TypeName = 11;
  LiteralNull(Binary& binary);

  Variable resolve(const Closure& closure) const;

  private:
};
}
