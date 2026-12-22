#include "Not.h"
#include "../Storage/VariablePrimitiveBool.h"

namespace Binary {
Not::Not(const char* binary, int offset)
  : subject(Instruction::Parse(binary, offset))
  , end(this->subject.get_end())
{
}

int Not::get_end() const
{
  return this->end;
}

Variable Not::resolve(const Closure& closure) const
{
  return VariablePrimitiveBool(!this->subject.resolve(closure).get_bool());
}
}
