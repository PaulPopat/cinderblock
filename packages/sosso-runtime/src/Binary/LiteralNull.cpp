#include "LiteralNull.h"

namespace Binary {
LiteralNull::LiteralNull(Binary* binary)
{
}

Mem LiteralNull::resolve(const Closure& closure) const
{
  return Mem::Null();
}
}
