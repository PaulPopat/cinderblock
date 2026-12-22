#include "Is.h"
#include "../Storage/VariablePrimitiveBool.h"

namespace Binary {
Is::Is(const char* binary, int offset)
  : left(Instruction::Parse(binary, offset))
  , right(Shape::Parse(binary, this->left.get_end()))
  , end(this->right.get_end())
{
}

int Is::get_end() const
{
  return this->end;
}

Variable Is::resolve(const Closure& closure) const
{
  auto matches = this->right.matches(this->left.resolve(closure));
  return VariablePrimitiveBool(matches);
}
}
