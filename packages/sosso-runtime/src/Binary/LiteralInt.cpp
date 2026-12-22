#include "LiteralInt.h"
#include "../Storage/VariablePrimitiveInt.h"
#include "extract.h"

namespace Binary {
LiteralInt::LiteralInt(const char* binary, int offset)
{
  this->end = offset + sizeof(int);
  this->value = *extract<int>(binary, offset);
}

int LiteralInt::get_end() const
{
  return this->end;
}

Variable LiteralInt::resolve(const Closure& closure) const
{
  return VariablePrimitiveInt(this->value);
}
}
