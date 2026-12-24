#include "Is.h"
#include "init.h"

namespace Binary {
Is::Is(Binary* binary)
{
  this->left = GetInstruction(binary);
  this->right = GetShape(binary);
}

Is::~Is()
{
  delete this->left;
  delete this->right;
}

Mem Is::resolve(const Closure& closure) const
{
  auto matches = this->right->matches(this->left->resolve(closure));
  return Mem::FromBool(matches);
}
}
