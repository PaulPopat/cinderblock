#include "App.h"
#include "CinderblockException.h"
#include <string>

namespace Binary {
App::App(Binary* binary)
{
  this->functions = binary->read_array<const CreateFunc*>([](Binary* binary) {
    return new CreateFunc(binary);
  });
}

App::~App()
{
  for (const auto& func : this->functions) {
    delete func;
  }
}

std::vector<const CreateFunc*> App::get_functions() const
{
  return this->functions;
}

const CreateFunc* App::find(std::string name) const
{
  for (const auto& func : this->functions) {
    if (func->get_name().compare(name) == 0) {
      return func;
    }
  }

  throw CinderblockException("Func not found");
}
}
