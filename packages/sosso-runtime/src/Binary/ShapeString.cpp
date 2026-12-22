#include "ShapeString.h"
#include "../Storage/VariablePrimitiveString.h"

namespace Binary {
ShapeString::ShapeString(Binary& binary)
{
}

const bool ShapeString::matches(const Variable& subject) const
{
  auto possible = VariablePrimitiveString::FromVariable(subject);
  if (possible == nullptr) {
    return false;
  }

  return true;
}
}
