#include "External.h"

namespace Binary {
External::External(const char* binary, int offset)
  : name(LiteralString(binary, offset))
  , end(this->name.get_end())
{
}

int External::get_end() const
{
  return this->end;
}

Variable External::resolve(const Closure& closure) const
{
  return *closure.search_global(this->name.get_value());
}
}
