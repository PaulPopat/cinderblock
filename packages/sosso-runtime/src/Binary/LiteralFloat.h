#pragma once

#include "Instruction.h"

namespace Binary {
class LiteralFloat : public Instruction {
  public:
  const static char TypeName = 8;
  LiteralFloat(const char* binary, int offset);

  int get_end() const;
  Variable resolve(const Closure& closure) const;

  private:
  float value;
  int end;
};
}
