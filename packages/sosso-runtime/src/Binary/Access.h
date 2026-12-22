#pragma once

#include "Instruction.h"

namespace Binary {
class Access : public Instruction {
  public:
  const static char TypeName = 0;
  Access(Binary& binary);
  ~Access();
  Variable resolve(const Closure& closure) const;

  private:
  Instruction subject;
  char* key;
};
}
