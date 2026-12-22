#include "LiteralNull.h"
#include "../Storage/VariablePrimitiveNull.h"

namespace Binary {
LiteralNull::LiteralNull(Binary& binary)
{
}

Variable LiteralNull::resolve(const Closure& closure) const
{
  return VariablePrimitiveNull();
}
}
