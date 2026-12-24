#include "ShapeNull.h"

namespace Binary {
ShapeNull::ShapeNull(Binary* binary)
{
}

const bool ShapeNull::matches(const Mem& subject) const
{
  return subject.is_null();
}
}
