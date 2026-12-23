#include "ShapeChar.h"

namespace Binary {
ShapeChar::ShapeChar(Binary& binary)
{
}

const bool ShapeChar::matches(const Mem& subject) const
{
  return subject.is_char();
}
}
