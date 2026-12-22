#include "CreateFunc.h"
#include "../Storage/VariablePipeable.h"
#include "extract.h"

namespace Binary {
CreateFunc::CreateFunc(const char* binary, int offset)
  : name(LiteralString(binary, offset))
  , no_args(binary[this->name.get_end()] != 0)
  , vars(extract_array<CreateFunc>(binary, this->name.get_end() + 1, [](const char* binary, int offset) {
           auto final = CreateFunc(binary, offset);
           ExtractArrayItemResult<CreateFunc> result = {
             final,
             final.get_end()
           };

           return result;
         }).data)
  , returns(Instruction::Parse(binary, vars.end().base()->get_end()))
  , end(this->returns.get_end())
{
}

const int CreateFunc::get_end() const
{
  return this->end;
}

std::string CreateFunc::get_name() const
{
  return this->name.get_value();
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
