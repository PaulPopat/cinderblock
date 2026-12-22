#include "ShapeTuple.h"
#include "../Storage/VariableTuple.h"
#include "extract.h"

namespace Binary {
struct ShapeTuplePart {
  LiteralString name;
  Shape value;
};

ShapeTuple::ShapeTuple(const char* binary, int offset)
{
  auto result = extract_array<ShapeTuplePart>(binary, offset, [](const char* binary, int offset) {
    auto name = LiteralString(binary, offset);
    auto value = Shape::Parse(binary, name.get_end());
    ExtractArrayItemResult<ShapeTuplePart> result = {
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

const int ShapeTuple::get_end() const
{
  return this->end;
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
