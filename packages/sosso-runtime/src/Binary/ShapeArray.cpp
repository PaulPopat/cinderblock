#include "ShapeArray.h"
#include "init.h"

namespace Binary {
ShapeArray::ShapeArray(Binary* binary)
{
  this->value = GetShape(binary);
}

const bool ShapeArray::matches(const Mem& subject) const
{
  for (const auto& value : subject.get_array()) {
    if (!this->value->matches(value)) {
      return false;
    }
  }

  return true;
}
}
