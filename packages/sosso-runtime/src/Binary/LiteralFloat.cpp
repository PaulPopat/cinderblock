#include "LiteralFloat.h"
#include "../Storage/VariablePrimitiveFloat.h"
#include "extract.h"

namespace Binary {
LiteralFloat::LiteralFloat(const char* binary, int offset)
{
  this->end = offset + sizeof(float);
  this->value = *extract<float>(binary, offset);
}

int LiteralFloat::get_end() const
{
  return this->end;
}

Variable LiteralFloat::resolve(const Closure& closure) const
{
  return VariablePrimitiveFloat(this->value);
}
}
