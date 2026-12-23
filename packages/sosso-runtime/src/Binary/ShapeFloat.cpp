#include "ShapeFloat.h"

namespace Binary {
ShapeFloat::ShapeFloat(Binary& binary)
{
}

const bool ShapeFloat::matches(const Mem& subject) const
{
  return subject.is_float();
}
}
