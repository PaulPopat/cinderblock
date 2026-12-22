#pragma once

#include "Instruction.h"
#include <string>

namespace Binary {
class LiteralString : public Instruction {
  public:
  const static char TypeName = 12;
  LiteralString(const char* binary, int offset);
  ~LiteralString();

  std::string get_value() const;
  Variable resolve(const Closure& closure) const;
  int get_end() const;

  private:
  char* data;
  int end;
};
}
