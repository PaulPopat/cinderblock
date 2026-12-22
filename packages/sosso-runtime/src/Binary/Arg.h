#pragma once

#include "Instruction.h"
#include "LiteralString.h"

namespace Binary {
class Arg : public Instruction {
  public:
  const static char TypeName = 1;
  Arg(const char* binary, int offset);
  int get_end() const;
  Storage::Variable resolve(const Storage::Closure& closure) const;

  private:
  LiteralString name;
  int end;
};
}
