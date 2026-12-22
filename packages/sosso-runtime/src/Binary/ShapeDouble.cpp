#include "ShapeDouble.h"
#include "../Storage/VariablePrimitiveDouble.h"

namespace Binary {
ShapeDouble::ShapeDouble(Binary& binary)
{
}

const bool ShapeDouble::matches(const Variable& subject) const
{
  auto possible = VariablePrimitiveDouble::FromVariable(subject);
  if (possible == nullptr) {
    return false;
  }

  return true;
}
}
