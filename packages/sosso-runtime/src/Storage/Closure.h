#pragma once

#include "Frame.h"
#include <string>
#include <vector>

namespace Storage {
class Closure {
  public:
  Closure(Frame globals, std::vector<Frame> frames);

  Mem search(std::string name) const;
  Closure with_frame(Frame frame) const;
  void add_variable(std::string name, Mem value);
  Mem search_global(std::string name) const;

  private:
  Frame globals;
  std::vector<Frame> frames;
};
}
