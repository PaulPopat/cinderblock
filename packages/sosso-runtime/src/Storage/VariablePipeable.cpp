#include "VariablePipeable.h"
#include "Mem.h"
#include <CinderblockException.h>
#include <emscripten/bind.h>

namespace Storage {
EMSCRIPTEN_DECLARE_VAL_TYPE(CinderBlockCallbackVal);

class PipeableResult {
  public:
  PipeableResult(const VariablePipeable* input)
    : var(Mem(input))
  {
  }

  CinderBlockCallbackVal invoke(val args)
  {
    try {
      auto res = this->var.operate_invoke(Mem::From(args));

      auto value = res.raw();

      auto result = val::object();
      result.set("is_success", true);
      result.set("data", value);

      return (CinderBlockCallbackVal)result;
    } catch (CinderblockException err) {
      auto result = val::object();
      result.set("is_success", false);
      result.set("error", err.what());

      return (CinderBlockCallbackVal)result;
    }
  }

  private:
  Mem var;
};

EMSCRIPTEN_BINDINGS(pipeable)
{
  class_<PipeableResult>("PipeableResult")
    .function("invoke", &PipeableResult::invoke, async());
  register_type<CinderBlockCallbackVal>("{ is_success: true, data: { type: number, data: any } } | { is_success: false, error: string }");
}

VariablePipeable::VariablePipeable(std::function<const Variable*(const Variable*)> implementation, bool no_args)
{
  this->implementation = implementation;
  this->no_args = no_args;
}

VariablePipeable::VariablePipeable(val value)
{
  this->no_args = false;
  this->implementation = [value](const Variable* args) {
    auto result = value(args->raw()).await();
    return Mem::From(result).get_var();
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
  result.set("data", val(PipeableResult(this)));

  return result;
}

const Variable* VariablePipeable::operate_invoke(const Variable* left) const
{
  return this->implementation(left);
}
}
