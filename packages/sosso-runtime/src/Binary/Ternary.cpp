#include "Ternary.h"
#include "../Storage/VariablePrimitiveBool.h"

namespace Binary {
Ternary::Ternary(Binary& binary)
  : predicate(Instruction::Parse(binary))
  , positive(Instruction::Parse(binary))
  , negative(Instruction::Parse(binary))
{
}

Variable Ternary::resolve(const Closure& closure) const
{
  auto predicate = VariablePrimitiveBool::FromVariable(this->predicate.resolve(closure));
  if (predicate->get_value()) {
    return this->positive.resolve(closure);
  }

  return this->negative.resolve(closure);
}
}
