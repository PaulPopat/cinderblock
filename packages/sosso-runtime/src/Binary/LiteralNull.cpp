#include "LiteralNull.h"
#include "../Storage/VariablePrimitiveNull.h"

namespace Binary {
LiteralNull::LiteralNull(const char* binary, int offset)
{
  this->end = offset;
}

int LiteralNull::get_end() const
{
  return this->end;
}

Variable LiteralNull::resolve(const Closure& closure) const
{
  return VariablePrimitiveNull();
}
}
