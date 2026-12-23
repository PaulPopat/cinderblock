#include "ShapePipeable.h"
#include "init.h"

namespace Binary {
ShapePipeable::ShapePipeable(Binary& binary)
  : args(binary.read_array<ShapeArg>([](Binary& binary) {
    return ShapeArg(binary);
  }))
  , returns(GetShape(binary))
{
}

const bool ShapePipeable::matches(const Mem& subject) const
{
  return subject.is_pipeable();
}
}
