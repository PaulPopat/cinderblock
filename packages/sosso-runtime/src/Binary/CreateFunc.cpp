#include "CreateFunc.h"
#include "init.h"

namespace Binary {
CreateFunc::CreateFunc(Binary* binary)
{
  this->name = binary->read_c_string();
  this->no_args = *binary->read<char>() != 0;
  this->vars = binary->read_array<const CreateFunc*>([](Binary* binary) {
    return new CreateFunc(binary);
  });
  this->sides = binary->read_array<const Instruction*>([](Binary* binary) {
    return GetInstruction(binary);
  });
  this->returns = GetInstruction(binary);
  this->args_shape = binary->read_array<const ShapeArg*>([](Binary* binary) {
    return new ShapeArg(binary);
  });
  this->returns_shape = GetShape(binary);
}

CreateFunc::~CreateFunc()
{
  delete this->name;
  for (const auto& var : this->vars) {
    delete var;
  }
  delete this->returns;
  for (const auto& shape : this->args_shape) {
    delete shape;
  }

  delete this->returns_shape;
}

std::string CreateFunc::get_name() const
{
  return this->name;
}

bool CreateFunc::get_no_args() const
{
  return this->no_args;
}

Mem CreateFunc::exec(const Closure& c, const Mem& args) const
{
  auto frame = Frame();
  auto closure = c.with_frame(&frame);
  for (const auto& part : args.get_struct()) {
    frame.add_variable(part.first, part.second);
  }

  for (const auto& var : this->vars) {
    if (var->get_no_args()) {
      frame.add_variable(
        var->get_name(),
        var->exec(closure, Mem::Null())
      );
    } else {
      frame.add_variable(
        var->get_name(),
        Mem::FromPipeable(
          [closure, var](const Mem& inner_args) {
            return var->exec(closure, inner_args);
          },
          var->get_no_args()
        )
      );
    }
  }

  for (const auto& side : this->sides) {
    side->resolve(closure);
  }

  return this->returns->resolve(closure);
}
}
