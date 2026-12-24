#include "LiteralLong.h"

namespace Binary {
LiteralLong::LiteralLong(Binary* binary)
{
  this->value = *binary->read<long long>();
}

Mem LiteralLong::resolve(const Closure& closure) const
{
  return Mem::FromLong(this->value);
}
}
