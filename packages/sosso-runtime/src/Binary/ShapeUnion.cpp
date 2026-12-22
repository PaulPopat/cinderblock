#include "ShapeUnion.h"
#include "../Storage/VariableTuple.h"

namespace Binary {
ShapeUnion::ShapeUnion(Binary& binary)
  : possible(binary.read_array<Shape>([](Binary& binary) {
    return Shape::Parse(binary);
  }))
{
}
const bool ShapeUnion::matches(const Variable& subject) const
{
  for (const auto& part : this->possible) {
    if (part.matches(subject)) {
      return true;
    }
  }

  return false;
}
}
