#include "Arg.h"

namespace Binary {
Arg::Arg(Binary* binary)
{
  this->name = binary->read_c_string();
}

Arg::~Arg()
{
  delete this->name;
}

Mem Arg::resolve(const Closure& closure) const
{
  return closure.search(this->name);
}
}
