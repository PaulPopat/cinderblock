#include "ShapePipeable.h"
#include "../Storage/VariablePipeable.h"
#include "extract.h"

namespace Binary {
ShapePipeable::ShapePipeable(const char* binary, int offset)
  : args(extract_array<ShapeArg>(binary, offset, [](const char* binary, int offset) {
           auto value = ShapeArg(binary, offset);
           ExtractArrayItemResult<ShapeArg> result = {
             value,
             value.get_end()
           };
           return result;
         }).data)
  , returns(Shape::Parse(binary, this->args.end().base()->get_end()))
  , end(this->returns.get_end())
{
}

const int ShapePipeable::get_end() const
{
  return this->end;
}

const bool ShapePipeable::matches(const Variable& subject) const
{
  auto possible = VariablePipeable::FromVariable(subject);
  if (possible == nullptr) {
    return false;
  }

  return true;
}
}
