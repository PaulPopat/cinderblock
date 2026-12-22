#include "LiteralFloat.h"
#include "../Storage/VariablePrimitiveFloat.h"

namespace Binary {
LiteralFloat::LiteralFloat(Binary& binary)
  : value(*binary.read<float>())
{
}

Variable LiteralFloat::resolve(const Closure& closure) const
{
  return VariablePrimitiveFloat(this->value);
}
}
