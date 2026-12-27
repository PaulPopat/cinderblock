#include "Func.h"

Metadata::Func::Func(Binary::Binary* binary)
{
  this->name = binary->read_c_string();
  this->id = binary->read_c_string();
  this->tags = binary->read_array<const Tag*>([](Binary::Binary* binary) {
    return new Tag(binary);
  });
}

Metadata::Func::~Func()
{
  delete this->name;
  delete this->id;
  for (const auto& tag : this->tags) {
    delete tag;
  }
}

std::string Metadata::Func::get_name() const
{
  return std::string(this->name);
}

std::string Metadata::Func::get_id() const
{
  return std::string(this->id);
}

std::vector<const Metadata::Tag*> Metadata::Func::get_tags() const
{
  return this->tags;
}
