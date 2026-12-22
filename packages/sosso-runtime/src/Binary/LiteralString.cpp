#include "LiteralString.h"
#include "../MemPool/Register.h"
#include "../Storage/VariablePrimitiveString.h"
#include "extract.h"

namespace Binary {
LiteralString::LiteralString(const char* binary, int offset)
{
  auto length = *extract<unsigned int>(binary, offset);

  offset += sizeof(unsigned int);

  this->data = new char[length]();
  MemPool::reference(this->data);
  for (unsigned int i = 0; i < length; i++) {
    this->data[i] = binary[offset + i];
  }

  this->end = offset + length;
}

LiteralString::~LiteralString()
{
  MemPool::unreference(this->data);
}

std::string LiteralString::get_value() const
{
  return this->data;
}

int LiteralString::get_end() const
{
  return this->end;
}

Variable LiteralString::resolve(const Closure& closure) const
{
  return VariablePrimitiveString(this->data);
}
}
