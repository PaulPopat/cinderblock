#include "LiteralInt.h"

namespace Binary {
LiteralInt::LiteralInt(Binary* binary)
{
  this->value = *binary->read<int>();
}

Mem LiteralInt::resolve(const Closure& closure) const
{
  return Mem::FromInt(this->value);
}
}
