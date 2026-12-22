#include "ShapeTuple.h"
#include "../Storage/VariableTuple.h"

namespace Binary {

ShapeTuple::ShapeTuple(Binary& binary)
  : values(binary.read_map<Shape>([](Binary& binary) {
    return Shape::Parse(binary);
  }))
{
}

const bool ShapeTuple::matches(const Variable& subject) const
{
  auto possible = VariableTuple::FromVariable(subject);
  if (possible == nullptr) {
    return false;
  }

  for (const auto& part : this->values) {
    auto candidate = possible->get(part.first);
    if (!part.second.matches(candidate)) {
      return false;
    }
  }

  return true;
}
}
