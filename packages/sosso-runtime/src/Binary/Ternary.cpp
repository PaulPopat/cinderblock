#include "Ternary.h"
#include "../Storage/VariablePrimitiveBool.h"

namespace Binary {
Ternary::Ternary(const char* binary, int offset)
  : predicate(Instruction::Parse(binary, offset))
  , positive(Instruction::Parse(binary, this->predicate.get_end()))
  , negative(Instruction::Parse(binary, this->positive.get_end()))
  , end(this->negative.get_end())
{
}

int Ternary::get_end() const
{
  return this->end;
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
