#include "Reference.h"
#include "../Storage/VariablePipeable.h"

namespace Binary {
Reference::Reference(Binary& binary)
  : name(binary.read_c_string())
{
}

Reference::~Reference()
{
  delete this->name;
}

Variable Reference::resolve(const Closure& closure) const
{
  auto result = *closure.search(this->name);
  auto pipeable_result = VariablePipeable::FromVariable(result);
  if (pipeable_result != nullptr && pipeable_result->get_no_args()) {
    return pipeable_result->invoke(VariableTuple());
  }

  return result;
}
}
