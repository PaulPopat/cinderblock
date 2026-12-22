#include "ShapeFloat.h"
#include "../Storage/VariablePrimitiveFloat.h"

namespace Binary {
ShapeFloat::ShapeFloat(Binary& binary)
{
}

const bool ShapeFloat::matches(const Variable& subject) const
{
  auto possible = VariablePrimitiveFloat::FromVariable(subject);
  if (possible == nullptr) {
    return false;
  }

  return true;
}
}
