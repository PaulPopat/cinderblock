#include "ShapeInt.h"
#include "../Storage/VariablePrimitiveInt.h"

namespace Binary {
ShapeInt::ShapeInt(Binary& binary)
{
}

const bool ShapeInt::matches(const Variable& subject) const
{
  auto possible = VariablePrimitiveInt::FromVariable(subject);
  if (possible == nullptr) {
    return false;
  }

  return true;
}
}
