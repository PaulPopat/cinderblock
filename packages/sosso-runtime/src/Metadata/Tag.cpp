#include "Tag.h"

Metadata::Tag::Tag(Binary::Binary* binary)
{
  this->key = binary->read_c_string();
  this->value = binary->read_c_string();
}

Metadata::Tag::~Tag()
{
  delete this->key;
  delete this->value;
}

std::string Metadata::Tag::get_key() const
{
  return std::string(this->key);
}

std::string Metadata::Tag::get_value() const
{
  return std::string(this->value);
}
