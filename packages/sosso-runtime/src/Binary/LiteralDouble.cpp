#include "LiteralDouble.h"

namespace Binary {
LiteralDouble::LiteralDouble(Binary& binary)
  : value(*binary.read<double>())
{
}

Mem LiteralDouble::resolve(const Closure& closure) const
{
  return Mem::FromDouble(this->value);
}
}
