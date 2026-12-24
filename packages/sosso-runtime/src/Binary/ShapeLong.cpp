#include "ShapeLong.h"

namespace Binary {
ShapeLong::ShapeLong(Binary* binary)
{
}

const bool ShapeLong::matches(const Mem& subject) const
{
  return subject.is_long();
}
}
