#include "ShapeArray.h"
#include "../Storage/VariableArray.h"

namespace Binary {
ShapeArray::ShapeArray(Binary& binary)
  : value(Shape::Parse(binary))
{
}

const bool ShapeArray::matches(const Variable& subject) const
{
  auto possible = VariableArray::FromVariable(subject);
  if (possible == nullptr) {
    return false;
  }

  for (const auto& value : possible->get_values()) {
    if (!this->value.matches(value)) {
      return false;
    }
  }

  return true;
}
}
