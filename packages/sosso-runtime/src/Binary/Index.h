#pragma once

#include "Binary.h"
#include "Instruction.h"

namespace Binary {
class Index : public Instruction {
  public:
  const static char TypeName = 19;
  Index(Binary* binary);
  ~Index();
  Mem resolve(const Closure& closure) const;

  private:
  const Instruction* subject;
  const Instruction* index;
};
}
