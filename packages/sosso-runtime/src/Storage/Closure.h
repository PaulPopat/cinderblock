#pragma once

#include "Frame.h"
#include "Variable.h"
#include <string>
#include <vector>

namespace Storage {
class Closure {
  public:
  Closure(Frame globals, std::vector<Frame> frames);

  const Variable* search(std::string name) const;
  Closure with_frame(Frame frame) const;
  void add_variable(std::string name, Variable& value);
  const Variable* search_global(std::string name) const;

  private:
  Frame globals;
  std::vector<Frame> frames;
};
}
