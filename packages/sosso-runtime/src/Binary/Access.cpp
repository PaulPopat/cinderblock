#include "Access.h"
#include "init.h"
#include "Binary.h"

using namespace Storage;

namespace Binary {
Access::Access(Binary& binary)
  : key(binary.read_c_string())
  , subject(GetInstruction(binary))
{
}

Access::~Access()
{
  delete this->key;
}

Mem Access::resolve(const Closure& closure) const
{
  auto subject = this->subject.resolve(closure);
  if (subject.is_null()) {
    return Mem::Null();
  }

  return subject.operate_access(Mem::FromString(this->key));
}
}
