#pragma once

#include "Binary.h"
#include "Instruction.h"
#include "LiteralString.h"

namespace Binary {
class ArrayAdd : public Instruction {
  public:
  const static char TypeName = 2;
  ArrayAdd(Binary* binary);
  ~ArrayAdd();
  Mem resolve(const Closure& closure) const;

  private:
  const Instruction* left;
  const Instruction* right;
};
}
