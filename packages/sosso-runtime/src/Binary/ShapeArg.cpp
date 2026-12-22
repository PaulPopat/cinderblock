#include "ShapeArg.h"
#include "../Storage/VariablePrimitiveString.h"

namespace Binary {
ShapeArg::ShapeArg(const char* binary, int offset)
  : name(LiteralString(binary, offset))
  , type(Shape::Parse(binary, this->name.get_end()))
  , end(this->type.get_end())
{
}

const int ShapeArg::get_end() const
{
  return this->end;
}

const bool ShapeArg::matches(const Variable& subject) const
{
  return true;
}
}
