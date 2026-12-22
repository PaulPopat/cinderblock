#include "Access.h"
#include "../Storage/VariablePrimitiveNull.h"
#include "../Storage/VariableTuple.h"

using namespace Storage;

namespace Binary {
Access::Access(Binary& binary)
  : key(binary.read_c_string())
  , subject(Instruction::Parse(binary))
{
}

Access::~Access()
{
  delete this->key;
}

Variable Access::resolve(const Closure& closure) const
{
  auto subject = VariableTuple::FromVariable(this->subject.resolve(closure));
  if (subject == nullptr) {
    return VariablePrimitiveNull();
  }

  return subject->get(this->key);
}
}
