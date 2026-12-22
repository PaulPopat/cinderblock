#include "LiteralBool.h"
#include "../Storage/VariablePrimitiveBool.h"

namespace Binary {
LiteralBool::LiteralBool(Binary& binary)
  : value(*binary.read<char>() != 0)
{
}

Variable LiteralBool::resolve(const Closure& closure) const
{
  return VariablePrimitiveBool(this->value);
}
}
