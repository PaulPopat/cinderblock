#pragma once

#include "Instruction.h"
#include "LiteralString.h"

namespace Binary {
class Access : public Instruction {
  public:
  const static char TypeName = 0;
  Access(const char* binary, int offset);
  int get_end() const;
  Variable resolve(const Closure& closure) const;

  private:
  Instruction subject;
  LiteralString key;
  int end;
};
}
