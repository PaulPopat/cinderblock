#include "VariablePipeable.h"

EMSCRIPTEN_DECLARE_VAL_TYPE(PipeableFunction);

namespace Storage {
VariablePipeable::VariablePipeable(std::function<const Variable*(const VariableTuple*)> implementation, bool no_args)
{
  this->implementation = implementation;
  this->no_args = no_args;
}

VariablePipeable::VariablePipeable(val value)
{
  this->no_args = false;
  this->implementation = [value](const VariableTuple* args) {
    auto result = value(args->raw()).await();
    return Variable::Parse(result);
  };
}

const bool VariablePipeable::get_no_args() const
{
  return this->no_args;
}

const val VariablePipeable::raw() const
{
  auto result = val::object();
  result.set("type", this->get_type_name());
  result.set("data", val((long long)&this->implementation));

  return result;
}

const Variable* VariablePipeable::invoke(const VariableTuple* args) const
{
  return this->implementation(args);
}
}
