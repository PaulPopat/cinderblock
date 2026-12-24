#include "ShapeArg.h"
#include "init.h"

namespace Binary {
ShapeArg::ShapeArg(Binary* binary)
{
  this->name = binary->read_c_string();
  this->type = GetShape(binary);
}

ShapeArg::~ShapeArg()
{
  delete this->name;
  delete this->type;
}

const bool ShapeArg::matches(const Mem& subject) const
{
  return true;
}
}
