#include "LiteralFloat.h"

namespace Binary {
LiteralFloat::LiteralFloat(Binary& binary)
  : value(*binary.read<float>())
{
}

Mem LiteralFloat::resolve(const Closure& closure) const
{
  return Mem::FromFloat(this->value);
}
}
