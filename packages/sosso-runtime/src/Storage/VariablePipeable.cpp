#include "VariablePipeable.h"
#include "CinderblockException.h"
#include "Mem.h"

namespace Storage {
VariablePipeable::VariablePipeable(
  std::function<std::shared_ptr<const Variable>(std::shared_ptr<const Variable>)> implementation,
  bool no_args
)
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

std::shared_ptr<const Variable> VariablePipeable::operate_invoke(std::shared_ptr<const Variable> left) const
{
  return this->implementation(left);
}

std::string VariablePipeable::serialise() const
{
  throw CinderblockException("Cannot serialise pipeables");
}
}
