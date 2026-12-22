#include "LiteralLong.h"
#include "../Storage/VariablePrimitiveLong.h"

namespace Binary {
LiteralLong::LiteralLong(Binary& binary)
  : value(*binary.read<long long>())
{
}

Variable LiteralLong::resolve(const Closure& closure) const
{
  return VariablePrimitiveLong(this->value);
}
}
