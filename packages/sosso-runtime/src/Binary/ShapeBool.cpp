#include "ShapeBool.h"
#include "../Storage/VariablePrimitiveBool.h"

namespace Binary {
ShapeBool::ShapeBool(Binary& binary)
{
}

const bool ShapeBool::matches(const Variable& subject) const
{
  auto possible = VariablePrimitiveBool::FromVariable(subject);
  if (possible == nullptr) {
    return false;
  }

  return true;
}
}
