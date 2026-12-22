#pragma once

#include "Instruction.h"

namespace Binary {
class LiteralLong : public Instruction {
  public:
  const static char TypeName = 10;
  LiteralLong(const char* binary, int offset);

  int get_end() const;
  Variable resolve(const Closure& closure) const;

  private:
  long long value;
  int end;
};
}
