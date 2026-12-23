#include "ShapeDouble.h"

namespace Binary {
ShapeDouble::ShapeDouble(Binary& binary)
{
}

const bool ShapeDouble::matches(const Mem& subject) const
{
  return subject.is_double();
}
}
