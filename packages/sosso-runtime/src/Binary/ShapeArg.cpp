#include "ShapeArg.h"
#include "../Storage/VariablePrimitiveString.h"

namespace Binary {
ShapeArg::ShapeArg(Binary& binary)
  : name(binary.read_c_string())
  , type(Shape::Parse(binary))
{
}

ShapeArg::~ShapeArg()
{
  delete this->name;
}

const bool ShapeArg::matches(const Variable& subject) const
{
  return true;
}
}
