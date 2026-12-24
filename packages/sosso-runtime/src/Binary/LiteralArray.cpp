#include "LiteralArray.h"
#include "init.h"

namespace Binary {
LiteralArray::LiteralArray(Binary* binary)
{
  this->values = binary->read_array<const Instruction*>([](Binary* binary) {
    return GetInstruction(binary);
  });
}

LiteralArray::~LiteralArray()
{
  for (const auto& var : this->values) {
    delete var;
  }
}

Mem LiteralArray::resolve(const Closure& closure) const
{
  auto input = std::vector<Mem>();
  for (const auto& instruction : this->values) {
    input.push_back(instruction->resolve(closure));
  }

  return Mem::FromArray(input);
}
}
