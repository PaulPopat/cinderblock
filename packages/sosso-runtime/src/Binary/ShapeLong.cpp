#include "ShapeLong.h"
#include "../Storage/VariablePrimitiveLong.h"

namespace Binary {
ShapeLong::ShapeLong(Binary& binary)
{
}

const bool ShapeLong::matches(const Variable& subject) const
{
  auto possible = VariablePrimitiveLong::FromVariable(subject);
  if (possible == nullptr) {
    return false;
  }

  return true;
}
}
