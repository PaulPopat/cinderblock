#include "ShapeBool.h"

namespace Binary {
ShapeBool::ShapeBool(Binary& binary)
{
}

const bool ShapeBool::matches(const Mem& subject) const
{
  return subject.is_bool();
}
}
