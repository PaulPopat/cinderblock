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

bool Metadata::Func::has_tag(std::string tag_name) const
{
  for (const auto& tag : this->tags) {
    if (tag_name.compare(tag->get_key()) == 0) {
      return true;
    }
  }

  return false;
}

bool Metadata::Func::has_tag_of(std::string tag_name, std::string tag_value) const
{
  for (const auto& tag : this->tags) {
    if (tag_name.compare(tag->get_key()) == 0 && tag_value.compare(tag->get_value()) == 0) {
      return true;
    }
  }

  return false;
}
