#include "Arg.h"

namespace Binary {
Arg::Arg(Binary& binary)
  : name(binary.read_c_string())
{
}

Arg::~Arg()
{
  delete this->name;
}

Storage::Variable Arg::resolve(const Storage::Closure& closure) const
{
  return *closure.search(this->name);
}
}
