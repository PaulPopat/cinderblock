#include "ShapeUnion.h"
#include "init.h"

namespace Binary {
ShapeUnion::ShapeUnion(Binary* binary)
{
  this->possible = binary->read_array<const Shape*>([](Binary* binary) {
    return GetShape(binary);
  });
}
const bool ShapeUnion::matches(const Mem& subject) const
{
  for (const auto& part : this->possible) {
    if (part->matches(subject)) {
      return true;
    }
  }

  return false;
}
}
