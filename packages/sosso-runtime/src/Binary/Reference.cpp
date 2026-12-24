#include "Reference.h"

namespace Binary {
Reference::Reference(Binary* binary)
{
  this->name = binary->read_c_string();
}

Reference::~Reference()
{
  delete this->name;
}

Mem Reference::resolve(const Closure& closure) const
{
  auto result = closure.search(this->name);
  if (result.is_pipeable() && result.get_no_args()) {
    return result.operate_invoke(Mem::Null());
  }

  return result;
}
}
