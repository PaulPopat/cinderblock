#include "LiteralLong.h"
#include "../Storage/VariablePrimitiveLong.h"
#include "extract.h"

namespace Binary {
LiteralLong::LiteralLong(const char* binary, int offset)
{
  this->end = offset + sizeof(long long);
  this->value = *extract<long long>(binary, offset);
}

int LiteralLong::get_end() const
{
  return this->end;
}

Variable LiteralLong::resolve(const Closure& closure) const
{
  return VariablePrimitiveLong(this->value);
}
}
