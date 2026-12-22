#include "CreateFunc.h"
#include "../Storage/VariablePipeable.h"

namespace Binary {
CreateFunc::CreateFunc(Binary& binary)
  : name(binary.read_c_string())
  , no_args(*binary.read<char>() != 0)
  , vars(binary.read_array<CreateFunc>([](Binary& binary) {
    return CreateFunc(binary);
  }))
  , returns(Instruction::Parse(binary))
{
}

CreateFunc::~CreateFunc()
{
  delete this->name;
}

std::string CreateFunc::get_name() const
{
  return this->name;
}

bool CreateFunc::get_no_args() const
{
  return this->no_args;
}

Variable CreateFunc::exec(const Closure& c, const VariableTuple& args) const
{
  auto frame = Frame();
  auto closure = c.with_frame(frame);
  for (const auto& part : args.get_parts()) {
    frame.add_variable(part.first, part.second);
  }

  for (const auto& var : this->vars) {
    if (var.get_no_args()) {
      auto args = VariableTuple();
      frame.add_variable(
        var.get_name(),
        var.exec(closure, args)
      );
    } else {
      frame.add_variable(
        var.get_name(),
        VariablePipeable(
          [closure, var](const VariableTuple& inner_args) {
            return var.exec(closure, inner_args);
          },
          var.no_args
        )
      );
    }
  }

  return this->returns.resolve(closure);
}
}
