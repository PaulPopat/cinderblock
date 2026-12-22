#include "LiteralDouble.h"
#include "../Storage/VariablePrimitiveDouble.h"

namespace Binary {
LiteralDouble::LiteralDouble(Binary& binary)
  : value(*binary.read<double>())
{
}

Variable LiteralDouble::resolve(const Closure& closure) const
{
  return VariablePrimitiveDouble(this->value);
}
}
