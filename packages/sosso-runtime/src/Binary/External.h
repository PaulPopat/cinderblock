#pragma once

#include "Instruction.h"
#include "LiteralString.h"

namespace Binary {
class External : public Instruction {
  public:
  const static char TypeName = 3;
  External(const char* binary, int offset);
  int get_end() const;
  Variable resolve(const Closure& closure) const;

  private:
  LiteralString name;
  int end;
};
}
