#include "Is.h"
#include "init.h"

namespace Binary {
Is::Is(Binary* binary)
{
  this->left = GetInstruction(binary);
  this->right = GetShape(binary);
}

Mem Is::resolve(const Closure& closure) const
{
  auto matches = this->right->matches(this->left->resolve(closure));
  return Mem::FromBool(matches);
}
}
