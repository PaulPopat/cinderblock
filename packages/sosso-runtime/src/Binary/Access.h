#pragma once

#include "Instruction.h"
#include "Binary.h"

namespace Binary {
class Access : public Instruction {
  public:
  const static char TypeName = 0;
  Access(Binary* binary);
  ~Access();
  Mem resolve(const Closure& closure) const;

  private:
  const Instruction* subject;
  char* key;
};
}
