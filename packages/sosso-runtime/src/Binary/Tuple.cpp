#include "Tuple.h"
#include "init.h"

namespace Binary {
struct TuplePart {
  LiteralString name;
  Instruction value;
};

Tuple::Tuple(Binary& binary)
  : values(binary.read_map<Instruction>([](Binary& binary) {
    return GetInstruction(binary);
  }))
{
}

Mem Tuple::resolve(const Closure& closure) const
{
  auto parts = std::map<std::string, Mem>();
  for (const auto& value : this->values) {
    parts[value.first] = value.second.resolve(closure);
  }

  return Mem::FromTuple(parts);
}
}
