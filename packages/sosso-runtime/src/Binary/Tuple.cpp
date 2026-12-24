#include "Tuple.h"
#include "init.h"

namespace Binary {
Tuple::Tuple(Binary* binary)
{
  this->values = binary->read_map<const Instruction*>([](Binary* binary) {
    return GetInstruction(binary);
  });
}

Tuple::~Tuple()
{
  for (const auto& var : this->values) {
    delete var.second;
  }
}

Mem Tuple::resolve(const Closure& closure) const
{
  auto parts = std::map<std::string, Mem>();
  for (const auto& value : this->values) {
    parts[value.first] = value.second->resolve(closure);
  }

  return Mem::FromTuple(parts);
}
}
