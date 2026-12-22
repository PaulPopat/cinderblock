#include "LiteralArray.h"
#include "../Storage/VariableArray.h"

namespace Binary {
LiteralArray::LiteralArray(Binary& binary)
  : values(binary.read_array<Instruction>([](Binary& binary) {
    return Instruction::Parse(binary);
  }))
{
}

Variable LiteralArray::resolve(const Closure& closure) const
{
  auto input = new std::vector<Variable>();
  for (const auto& instruction : this->values) {
    input->push_back(instruction.resolve(closure));
  }

  return VariableArray(input);
}
}
