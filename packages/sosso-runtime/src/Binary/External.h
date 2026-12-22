#pragma once

#include "Instruction.h"

namespace Binary {
class External : public Instruction {
  public:
  const static char TypeName = 3;
  External(Binary& binary);
  ~External();
  Variable resolve(const Closure& closure) const;

  private:
  char* name;
};
}
