#pragma once

#include "Instruction.h"

namespace Binary {
class LiteralBool : public Instruction {
  public:
  const static char TypeName = 5;
  LiteralBool(const char* binary, int offset);

  int get_end() const;
  Variable resolve(const Closure& closure) const;

  private:
  bool value;
  int end;
};
}
