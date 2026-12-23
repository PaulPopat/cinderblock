#include "Ternary.h"
#include "init.h"

namespace Binary {
Ternary::Ternary(Binary& binary)
  : predicate(GetInstruction(binary))
  , positive(GetInstruction(binary))
  , negative(GetInstruction(binary))
{
}

Mem Ternary::resolve(const Closure& closure) const
{
  if (this->predicate.resolve(closure).get_bool()) {
    return this->positive.resolve(closure);
  }

  return this->negative.resolve(closure);
}
}
