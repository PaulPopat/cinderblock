#pragma once

#include "Binary.h"
#include "Instruction.h"

namespace Binary {
class Arg : public Instruction {
  public:
  const static char TypeName = 1;
  Arg(Binary& binary);
  ~Arg();
  Mem resolve(const Closure& closure) const;

  private:
  char* name;
};
}
