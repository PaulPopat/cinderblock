#pragma once

#include "Instruction.h"
#include "LiteralString.h"

namespace Binary {
class Index : public Instruction {
  public:
  const static char TypeName = 19;
  Index(Binary& binary);
  Variable resolve(const Closure& closure) const;

  private:
  Instruction subject;
  Instruction index;
};
}
