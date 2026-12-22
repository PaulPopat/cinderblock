#include "Reference.h"
#include "../Storage/VariablePipeable.h"

namespace Binary {
Reference::Reference(const char* binary, int offset)
  : name(LiteralString(binary, offset))
  , end(this->name.get_end())
{
}

int Reference::get_end() const
{
  return this->end;
}

Variable Reference::resolve(const Closure& closure) const
{
  auto result = *closure.search(this->name.get_value());
  auto pipeable_result = VariablePipeable::FromVariable(result);
  if (pipeable_result != nullptr && pipeable_result->get_no_args()) {
    return pipeable_result->invoke(VariableTuple());
  }

  return result;
}
}
