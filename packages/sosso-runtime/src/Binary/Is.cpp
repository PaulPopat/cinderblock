#include "Is.h"
#include "../Storage/VariablePrimitiveBool.h"

namespace Binary {
Is::Is(Binary& binary)
  : left(Instruction::Parse(binary))
  , right(Shape::Parse(binary))
{
}

Variable Is::resolve(const Closure& closure) const
{
  auto matches = this->right.matches(this->left.resolve(closure));
  return VariablePrimitiveBool(matches);
}
}
