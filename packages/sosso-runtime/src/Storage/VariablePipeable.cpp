#include "VariablePipeable.h"
#include "Mem.h"

namespace Storage {
VariablePipeable::VariablePipeable(std::function<const Variable*(const Variable*)> implementation, bool no_args)
{
  this->implementation = implementation;
  this->no_args = no_args;
}

bool VariablePipeable::is_pipeable() const
{
  return true;
}

bool VariablePipeable::get_no_args() const
{
  return this->no_args;
}

const Variable* VariablePipeable::operate_invoke(const Variable* left) const
{
  return this->implementation(left);
}
}
