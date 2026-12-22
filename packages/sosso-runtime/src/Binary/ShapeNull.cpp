#include "ShapeNull.h"
#include "../Storage/VariablePrimitiveNull.h"

namespace Binary {
ShapeNull::ShapeNull(Binary& binary)
{
}

const bool ShapeNull::matches(const Variable& subject) const
{
  auto possible = VariablePrimitiveNull::FromVariable(subject);
  if (possible == nullptr) {
    return false;
  }

  return true;
}
}
