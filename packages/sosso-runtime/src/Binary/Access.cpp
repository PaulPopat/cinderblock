#include "Access.h"
#include "Binary.h"
#include "init.h"

using namespace Storage;

namespace Binary {
Access::Access(Binary* binary)
{
  this->key = binary->read_c_string();
  this->subject = GetInstruction(binary);
}

Access::~Access()
{
  delete this->key;
  delete this->subject;
}

Mem Access::resolve(const Closure& closure) const
{
  auto subject = this->subject->resolve(closure);
  if (subject.is_null()) {
    return Mem::Null();
  }

  return subject.operate_access(Mem::FromString(this->key));
}
}
