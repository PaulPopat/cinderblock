#include "ShapeUnknown.h"

namespace Binary {
ShapeUnknown::ShapeUnknown(Binary& binary)
{
}

const bool ShapeUnknown::matches(const Variable& subject) const
{
  return true;
}
}
