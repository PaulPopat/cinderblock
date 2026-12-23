#pragma once

#include "Binary.h"
#include "Instruction.h"
#include <string>

namespace Binary {
class LiteralString : public Instruction {
  public:
  const static char TypeName = 12;
  LiteralString(Binary& binary);
  ~LiteralString();

  std::string get_value() const;
  Mem resolve(const Closure& closure) const;

  private:
  char* data;
};
}
