#include "LiteralString.h"

namespace Binary {
LiteralString::LiteralString(Binary* binary)
{
  this->data = binary->read_c_string();
}

LiteralString::~LiteralString()
{
  delete this->data;
}

std::string LiteralString::get_value() const
{
  return this->data;
}

Mem LiteralString::resolve(const Closure& closure) const
{
  return Mem::FromString(this->data);
}
}
