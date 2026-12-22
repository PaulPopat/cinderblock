#include "LiteralInt.h"
#include "../Storage/VariablePrimitiveInt.h"

namespace Binary {
LiteralInt::LiteralInt(Binary& binary)
  : value(*binary.read<int>())
{
}

Variable LiteralInt::resolve(const Closure& closure) const
{
  return VariablePrimitiveInt(this->value);
}
}
