#pragma once

#include "Instruction.h"
#include <vector>

namespace Binary {
class LiteralArray : public Instruction {
  public:
  const static char TypeName = 4;
  LiteralArray(const char* binary, int offset);

  int get_end() const;
  Variable resolve(const Closure& closure) const;

  private:
  std::vector<Instruction> values;
  int end;
};
}
