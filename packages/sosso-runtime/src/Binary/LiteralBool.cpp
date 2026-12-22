#include "LiteralBool.h"
#include "../Storage/VariablePrimitiveBool.h"

namespace Binary {
LiteralBool::LiteralBool(const char* binary, int offset)
{
  this->value = binary[offset] != 0;
  this->end = offset + 1;
}

int LiteralBool::get_end() const
{
  return this->end;
}

Variable LiteralBool::resolve(const Closure& closure) const
{
  return VariablePrimitiveBool(this->value);
}
}
