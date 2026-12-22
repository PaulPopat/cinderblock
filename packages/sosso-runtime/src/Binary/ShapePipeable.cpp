#include "ShapePipeable.h"
#include "../Storage/VariablePipeable.h"

namespace Binary {
ShapePipeable::ShapePipeable(Binary& binary)
  : args(binary.read_array<ShapeArg>([](Binary& binary) {
    return ShapeArg(binary);
  }))
  , returns(Shape::Parse(binary))
{
}

const bool ShapePipeable::matches(const Variable& subject) const
{
  auto possible = VariablePipeable::FromVariable(subject);
  if (possible == nullptr) {
    return false;
  }

  return true;
}
}
