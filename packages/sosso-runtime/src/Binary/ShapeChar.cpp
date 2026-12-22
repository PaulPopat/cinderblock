#include "ShapeChar.h"
#include "../Storage/VariablePrimitiveChar.h"

namespace Binary {
ShapeChar::ShapeChar(Binary& binary)
{
}

const bool ShapeChar::matches(const Variable& subject) const
{
  auto possible = VariablePrimitiveChar::FromVariable(subject);
  if (possible == nullptr) {
    return false;
  }

  return true;
}
}
