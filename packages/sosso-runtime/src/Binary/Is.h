#pragma once

#include "Binary.h"
#include "Instruction.h"
#include "Shape.h"

namespace Binary {
class Is : public Instruction {
  public:
  const static char TypeName = 18;
  Is(Binary* binary);
  ~Is();
  Mem resolve(const Closure& closure) const;

  private:
  const Instruction* left;
  const Shape* right;
};
}
