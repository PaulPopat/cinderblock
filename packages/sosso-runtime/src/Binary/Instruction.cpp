#include "Instruction.h"

namespace Binary {
Mem Instruction::resolve(const Closure& closure) const
{
  return Mem::Null();
}
}
