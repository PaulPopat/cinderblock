#include "LiteralDouble.h"

namespace Binary {
LiteralDouble::LiteralDouble(Binary* binary)
{
  auto chars = binary->read_c_string();
  this->value = std::stod(chars);
  delete chars;
}

Mem LiteralDouble::resolve(const Closure& closure) const
{
  return Mem::FromDouble(this->value);
}
}
