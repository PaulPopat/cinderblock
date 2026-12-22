#include "LiteralString.h"
#include "../MemPool/Register.h"
#include "../Storage/VariablePrimitiveString.h"

namespace Binary {
LiteralString::LiteralString(Binary& binary)
  : data(binary.read_c_string())
{
  MemPool::reference(this->data);
}

LiteralString::~LiteralString()
{
  MemPool::unreference(this->data);
}

std::string LiteralString::get_value() const
{
  return this->data;
}

Variable LiteralString::resolve(const Closure& closure) const
{
  return VariablePrimitiveString(this->data);
}
}
