#pragma once

#include "Binary.h"
#include "Instruction.h"
#include "LiteralString.h"
#include <map>

namespace Binary {
class Tuple : public Instruction {
  public:
  const static char TypeName = 17;
  Tuple(Binary* binary);
  ~Tuple();

  Mem resolve(const Closure& closure) const;

  private:
  std::map<std::string, const Instruction*> values;
};
}
