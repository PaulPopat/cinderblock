#pragma once

#include "Instruction.h"

namespace Binary {
class Not : public Instruction {
  public:
  const static char TypeName = 13;
  Not(Binary& binary);
  Variable resolve(const Closure& closure) const;

  private:
  Instruction subject;
};
}
