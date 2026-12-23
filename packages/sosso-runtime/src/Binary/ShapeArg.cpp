#include "ShapeArg.h"
#include "init.h"

namespace Binary {
ShapeArg::ShapeArg(Binary& binary)
  : name(binary.read_c_string())
  , type(GetShape(binary))
{
}

ShapeArg::~ShapeArg()
{
  delete this->name;
}

const bool ShapeArg::matches(const Mem& subject) const
{
  return true;
}
}
