#include "ShapeInt.h"

namespace Binary {
ShapeInt::ShapeInt(Binary& binary)
{
}

const bool ShapeInt::matches(const Mem& subject) const
{
  return subject.is_int();
}
}
