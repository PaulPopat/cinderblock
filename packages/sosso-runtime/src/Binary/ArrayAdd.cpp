#include "ArrayAdd.h"
#include "init.h"

namespace Binary {
ArrayAdd::ArrayAdd(Binary* binary)
{
  this->left = GetInstruction(binary);
  this->right = GetInstruction(binary);
}

Mem ArrayAdd::resolve(const Closure& closure) const
{
  auto raw_right = this->right->resolve(closure);

  auto result = std::vector<Mem>();
  for (const auto& var : this->left->resolve(closure).get_array()) {
    result.push_back(var);
  }

  for (const auto& var : this->right->resolve(closure).get_array()) {
    result.push_back(var);
  }

  return Mem::FromArray(result);
}
}
