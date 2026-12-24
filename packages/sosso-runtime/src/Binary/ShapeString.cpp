#include "ShapeString.h"

namespace Binary {
ShapeString::ShapeString(Binary* binary)
{
}

const bool ShapeString::matches(const Mem& subject) const
{
  return subject.is_string();
}
}
