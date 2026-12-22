#include "Tuple.h"
#include "../Storage/VariableTuple.h"

namespace Binary {
struct TuplePart {
  LiteralString name;
  Instruction value;
};

Tuple::Tuple(Binary& binary)
  : values(binary.read_map<Instruction>([](Binary& binary) {
    return Instruction::Parse(binary);
  }))
{
}

Variable Tuple::resolve(const Closure& closure) const
{
  auto parts = new std::map<std::string, Variable>();
  for (const auto& value : this->values) {
    parts[0][value.first] = value.second.resolve(closure);
  }

  return VariableTuple(parts);
}
}
