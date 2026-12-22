#include "LiteralDouble.h"
#include "../Storage/VariablePrimitiveDouble.h"
#include "extract.h"

namespace Binary {
LiteralDouble::LiteralDouble(const char* binary, int offset)
{
  this->end = offset + sizeof(double);
  this->value = *extract<double>(binary, offset);
}

int LiteralDouble::get_end() const
{
  return this->end;
}

Variable LiteralDouble::resolve(const Closure& closure) const
{
  return VariablePrimitiveDouble(this->value);
}
}
