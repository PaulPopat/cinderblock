#pragma once

#include "Instruction.h"

namespace Binary {
class Arg : public Instruction {
  public:
  const static char TypeName = 1;
  Arg(Binary& binary);
  ~Arg();
  Storage::Variable resolve(const Storage::Closure& closure) const;

  private:
  char* name;
};
}
