#include "Ternary.h"
#include "init.h"

namespace Binary {
Ternary::Ternary(Binary* binary)
{
  this->predicate = GetInstruction(binary);
  this->positive = GetInstruction(binary);
  this->negative = GetInstruction(binary);
}

Ternary::~Ternary()
{
  delete this->predicate;
  delete this->positive;
  delete this->negative;
}

Mem Ternary::resolve(const Closure& closure) const
{
  if (this->predicate->resolve(closure).get_bool()) {
    return this->positive->resolve(closure);
  }

  return this->negative->resolve(closure);
}
}
