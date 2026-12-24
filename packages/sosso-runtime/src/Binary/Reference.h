#pragma once

#include "Binary.h"
#include "Instruction.h"

namespace Binary {
class Reference : public Instruction {
  public:
  const static char TypeName = 15;
  Reference(Binary* binary);
  ~Reference();
  Mem resolve(const Closure& closure) const;

  private:
  char* name;
};
}
