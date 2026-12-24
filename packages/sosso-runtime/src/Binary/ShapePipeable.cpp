#include "ShapePipeable.h"
#include "init.h"

namespace Binary {
ShapePipeable::ShapePipeable(Binary* binary)
{
  this->args = binary->read_array<const ShapeArg*>([](Binary* binary) {
    return new ShapeArg(binary);
  });
  this->returns = GetShape(binary);
}

ShapePipeable::~ShapePipeable()
{
  for (const auto& var : this->args) {
    delete var;
  }
  delete this->returns;
}

const bool ShapePipeable::matches(const Mem& subject) const
{
  return subject.is_pipeable();
}
}
