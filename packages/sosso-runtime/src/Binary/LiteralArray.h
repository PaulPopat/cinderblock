#pragma once

#include "Binary.h"
#include "Instruction.h"
#include <vector>

namespace Binary {
class LiteralArray : public Instruction {
  public:
  const static char TypeName = 4;
  LiteralArray(Binary* binary);
  ~LiteralArray();

  Mem resolve(const Closure& closure) const;

  private:
  std::vector<const Instruction*> values;
};
}
