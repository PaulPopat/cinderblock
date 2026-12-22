#include "Not.h"
#include "../Storage/VariablePrimitiveBool.h"

namespace Binary {
Not::Not(Binary& binary)
  : subject(Instruction::Parse(binary))
{
}

Variable Not::resolve(const Closure& closure) const
{
  return VariablePrimitiveBool(!this->subject.resolve(closure).get_bool());
}
}
