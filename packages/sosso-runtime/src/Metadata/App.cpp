#include "App.h"
#include "Binary/Binary.h"

Metadata::App::App(Binary::Binary* binary)
{
  this->funcs = binary->read_array<const Func*>([](Binary::Binary* binary) {
    return new Func(binary);
  });
}

Metadata::App::~App()
{
  for (const auto& func : this->funcs) {
    delete func;
  }
}

const Metadata::Func* Metadata::App::find_func(std::string name) const
{
  for (const auto func : this->funcs) {
    if (name.compare(func->get_name()) == 0) {
      return func;
    }
  }

  return nullptr;
}

std::vector<const Metadata::Func*> Metadata::App::find_funcs_with_tag(std::string tag_name) const
{
  auto result = std::vector<const Func*>();

  for (const auto func : this->funcs) {
    if (func->has_tag(tag_name)) {
      result.push_back(func);
    }
  }

  return result;
}

std::vector<const Metadata::Func*> Metadata::App::find_funcs_with_tag_of(std::string tag_name, std::string tag_value) const
{
  auto result = std::vector<const Func*>();

  for (const auto func : this->funcs) {
    if (func->has_tag_of(tag_name, tag_value)) {
      result.push_back(func);
    }
  }

  return result;
}
