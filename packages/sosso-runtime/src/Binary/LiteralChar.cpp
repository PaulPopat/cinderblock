#include "LiteralChar.h"

namespace Binary {
LiteralChar::LiteralChar(Binary* binary)
{
  this->value = *binary->read<char>();
}

Mem LiteralChar::resolve(const Closure& closure) const
{
  return Mem::FromChar(this->value);
}
}
