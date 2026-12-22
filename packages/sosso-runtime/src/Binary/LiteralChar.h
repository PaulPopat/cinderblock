#pragma once

#include "Instruction.h"

namespace Binary {
class LiteralChar : public Instruction {
  public:
  const static char TypeName = 6;
  LiteralChar(const char* binary, int offset);

  int get_end() const;
  Variable resolve(const Closure& closure) const;

  private:
  char value;
  int end;
};
}
