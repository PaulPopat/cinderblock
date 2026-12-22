#pragma once

#include "Instruction.h"

namespace Binary {
class LiteralInt : public Instruction {
  public:
  const static char TypeName = 9;
  LiteralInt(const char* binary, int offset);

  int get_end() const;
  Variable resolve(const Closure& closure) const;

  private:
  int value;
  int end;
};
}
