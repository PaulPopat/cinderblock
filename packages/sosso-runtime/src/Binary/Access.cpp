#include "Access.h"
#include "../Storage/VariablePrimitiveNull.h"
#include "../Storage/VariableTuple.h"

using namespace Storage;

namespace Binary {
Access::Access(const char* binary, int offset)
  : key(LiteralString(binary, offset))
  , subject(Instruction::Parse(binary, this->key.get_end()))
  , end(this->subject.get_end())
{
}

int Access::get_end() const
{
  return this->end;
}

Variable Access::resolve(const Closure& closure) const
{
  auto subject = VariableTuple::FromVariable(this->subject.resolve(closure));
  if (subject == nullptr) {
    return VariablePrimitiveNull();
  }

  return subject->get(this->key.get_value());
}
}
