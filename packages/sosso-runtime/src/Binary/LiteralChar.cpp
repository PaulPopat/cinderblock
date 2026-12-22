#include "LiteralChar.h"
#include "../Storage/VariablePrimitiveChar.h"

namespace Binary {
LiteralChar::LiteralChar(Binary& binary)
  : value(*binary.read<char>())
{
}

Variable LiteralChar::resolve(const Closure& closure) const
{
  return VariablePrimitiveChar(this->value);
}
}
