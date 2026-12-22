#include "LiteralChar.h"
#include "../Storage/VariablePrimitiveChar.h"

namespace Binary {
LiteralChar::LiteralChar(const char* binary, int offset)
{
  this->value = binary[offset];
  this->end = offset + 1;
}

int LiteralChar::get_end() const
{
  return this->end;
}

Variable LiteralChar::resolve(const Closure& closure) const
{
  return VariablePrimitiveChar(this->value);
}
}
