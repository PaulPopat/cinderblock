#pragma once

#include "Binary.h"
#include "Instruction.h"

namespace Binary {
class External : public Instruction {
  public:
  const static char TypeName = 3;
  External(Binary* binary);
  ~External();
  Mem resolve(const Closure& closure) const;

  private:
  char* name;
};
}
