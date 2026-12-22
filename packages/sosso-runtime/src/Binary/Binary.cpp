#include "Binary.h"

Binary::Binary::Binary(const char* data)
{
  this->data = data;
  this->offset = 0U;
}

char* Binary::Binary::read_c_string()
{
  auto length = *this->read<unsigned int>();
  auto data = new char[length]();
  for (unsigned int i = 0; i < length; i++) {
    data[i] = *this->read<char>();
  }

  return data;
}
