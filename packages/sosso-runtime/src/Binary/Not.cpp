#include "Not.h"
#include "init.h"

namespace Binary {
Not::Not(Binary& binary)
  : subject(GetInstruction(binary))
{
}

Mem Not::resolve(const Closure& closure) const
{
  return Mem::FromBool(!this->subject.resolve(closure).get_bool());
}
}
