#pragma once

#include "CreateFunc.h"
#include <string>
#include <vector>

namespace Binary {
class App {
  public:
  App(const char* binary);

  std::vector<CreateFunc> get_functions() const;
  const CreateFunc& find(std::string name) const;

  private:
  std::vector<CreateFunc> functions;
};
}
