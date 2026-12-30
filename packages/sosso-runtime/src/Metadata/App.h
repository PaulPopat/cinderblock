#pragma once

#include "Binary/Binary.h"
#include "Func.h"

namespace Metadata {
class App {
  public:
  App(Binary::Binary* binary);
  ~App();

  const Func* find_func(std::string name) const;
  std::vector<const Func*> find_funcs_with_tag(std::string tag_name) const;
  std::vector<const Func*> find_funcs_with_tag_of(std::string tag_name, std::string tag_value) const;

  private:
  std::vector<const Func*> funcs;
};
}
