#include "Is.h"
#include "init.h"

namespace Binary {
Is::Is(Binary& binary)
  : left(GetInstruction(binary))
  , right(GetShape(binary))
{
}

Mem Is::resolve(const Closure& closure) const
{
  auto matches = this->right.matches(this->left.resolve(closure));
  return Mem::FromBool(matches);
}
}
