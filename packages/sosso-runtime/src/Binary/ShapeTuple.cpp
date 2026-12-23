#include "ShapeTuple.h"
#include "init.h"

namespace Binary {

ShapeTuple::ShapeTuple(Binary& binary)
  : values(binary.read_map<Shape>([](Binary& binary) {
    return GetShape(binary);
  }))
{
}

const bool ShapeTuple::matches(const Mem& subject) const
{
  auto struct_data = subject.get_struct();

  for (const auto& part : this->values) {
    auto candidate = struct_data[part.first];
    if (!part.second.matches(candidate)) {
      return false;
    }
  }

  return true;
}
}
