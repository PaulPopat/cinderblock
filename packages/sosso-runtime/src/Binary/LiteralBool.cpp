#include "LiteralBool.h"

namespace Binary {
LiteralBool::LiteralBool(Binary* binary)
{
  this->value = *binary->read<char>() != 0;
}

Mem LiteralBool::resolve(const Closure& closure) const
{
  return Mem::FromBool(this->value);
}
}
