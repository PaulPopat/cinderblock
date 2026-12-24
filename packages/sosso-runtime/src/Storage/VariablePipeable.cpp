#include "VariablePipeable.h"
#include "Mem.h"

EMSCRIPTEN_DECLARE_VAL_TYPE(PipeableFunction);

namespace Storage {
VariablePipeable::VariablePipeable(std::function<const Variable*(const Variable*)> implementation, bool no_args)
{
  this->implementation = implementation;
  this->exportable = [this](const Mem& args) {
    return Mem(this->implementation(args.get_var()));
  };
  this->no_args = no_args;
}

VariablePipeable::VariablePipeable(val value)
{
  this->no_args = false;
  this->implementation = [value](const Variable* args) {
    auto result = value(args->raw()).await();
    return Mem::From(result).get_var();
  };
  this->exportable = [this](const Mem& args) {
    return Mem(this->implementation(args.get_var()));
  };
}

bool VariablePipeable::is_pipeable() const
{
  return true;
}

bool VariablePipeable::get_no_args() const
{
  return this->no_args;
}

val VariablePipeable::raw() const
{
  auto result = val::object();
  result.set("type", 1);
  result.set("data", val((long long)&this->exportable));

  return result;
}

const Variable* VariablePipeable::operate_invoke(const Variable* left) const
{
  return this->implementation(left);
}
}
