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
