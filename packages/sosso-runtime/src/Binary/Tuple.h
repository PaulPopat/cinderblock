#pragma once

#include "Instruction.h"
#include "LiteralString.h"
#include <map>

namespace Binary {
class Tuple : public Instruction {
  public:
  const static char TypeName = 17;
  Tuple(Binary& binary);

  Variable resolve(const Closure& closure) const;

  private:
  std::map<std::string, Instruction> values;
};
}
