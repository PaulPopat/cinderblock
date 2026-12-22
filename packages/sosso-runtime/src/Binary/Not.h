#pragma once

#include "Instruction.h"

namespace Binary {
class Not : public Instruction {
  public:
  const static char TypeName = 13;
  Not(const char* binary, int offset);
  int get_end() const;
  Variable resolve(const Closure& closure) const;

  private:
  Instruction subject;
  int end;
};
}
