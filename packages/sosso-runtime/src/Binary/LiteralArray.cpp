#include "LiteralArray.h"
#include "../Storage/VariableArray.h"
#include "extract.h"

namespace Binary {
LiteralArray::LiteralArray(const char* binary, int offset)
{
  auto result = extract_array<Instruction>(binary, offset, [](const char* binary, int offset) {
    auto next = Instruction::Parse(binary, offset);
    ExtractArrayItemResult<Instruction> result = { next, next.get_end() };
    return result;
  });

  this->end = result.offset;
  this->values = result.data;
}

int LiteralArray::get_end() const
{
  return this->end;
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
