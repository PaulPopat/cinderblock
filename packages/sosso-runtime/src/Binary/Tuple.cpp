#include "Tuple.h"
#include "../Storage/VariableTuple.h"
#include "LiteralString.h"
#include "extract.h"

namespace Binary {
struct TuplePart {
  LiteralString name;
  Instruction value;
};

Tuple::Tuple(const char* binary, int offset)
{
  auto result = extract_array<TuplePart>(binary, offset, [](const char* binary, int offset) {
    auto name = LiteralString(binary, offset);
    auto value = Instruction::Parse(binary, name.get_end());
    ExtractArrayItemResult<TuplePart> result = {
      { name, value },
      value.get_end()
    };
    return result;
  });

  this->end = result.offset;
  for (const auto& entry : result.data) {
    this->values[entry.name.get_value()] = entry.value;
  }
}

int Tuple::get_end() const
{
  return this->end;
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
