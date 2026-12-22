#pragma once

#include "Instruction.h"
#include <string>

namespace Binary {
class LiteralString : public Instruction {
  public:
  const static char TypeName = 12;
  LiteralString(Binary& binary);
  ~LiteralString();

  std::string get_value() const;
  Variable resolve(const Closure& closure) const;

  private:
  char* data;
};
}
