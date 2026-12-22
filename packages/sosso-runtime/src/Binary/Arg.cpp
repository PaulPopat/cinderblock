#include "Arg.h"

namespace Binary {
Arg::Arg(const char* binary, int offset)
  : name(LiteralString(binary, offset))
  , end(this->name.get_end())
{
}

int Arg::get_end() const
{
  return this->end;
}

Storage::Variable Arg::resolve(const Storage::Closure& closure) const
{
  return *closure.search(this->name.get_value());
}
}
