#include "Not.h"
#include "init.h"

namespace Binary {
Not::Not(Binary* binary)
{
  this->subject = GetInstruction(binary);
}

Not::~Not()
{
  delete this->subject;
}

Mem Not::resolve(const Closure& closure) const
{
  return Mem::FromBool(!this->subject->resolve(closure).get_bool());
}
}
