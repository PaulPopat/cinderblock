#pragma once

#include "Instruction.h"

namespace Binary {
class LiteralNull : public Instruction {
  public:
  const static char TypeName = 11;
  LiteralNull(const char* binary, int offset);

  int get_end() const;
  Variable resolve(const Closure& closure) const;

  private:
  int end;
};
}
