#include "ShapeUnknown.h"

namespace Binary {
ShapeUnknown::ShapeUnknown(Binary* binary)
{
}

const bool ShapeUnknown::matches(const Mem& subject) const
{
  return true;
}
}
