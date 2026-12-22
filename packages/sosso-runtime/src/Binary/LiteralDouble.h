#pragma once

#include "Instruction.h"

namespace Binary {
class LiteralDouble : public Instruction {
  public:
  const static char TypeName = 7;
  LiteralDouble(const char* binary, int offset);

  int get_end() const;
  Variable resolve(const Closure& closure) const;

  private:
  double value;
  int end;
};
}
