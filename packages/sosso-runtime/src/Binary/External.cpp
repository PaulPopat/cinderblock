#include "External.h"

namespace Binary {
External::External(Binary* binary)
{
  this->name = binary->read_c_string();
}

External::~External()
{
  delete this->name;
}

Mem External::resolve(const Closure& closure) const
{
  return closure.search_global(this->name);
}
}
