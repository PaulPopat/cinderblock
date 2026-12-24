#pragma once

#include "Frame.h"
#include <string>
#include <vector>

namespace Storage {
class Closure {
  public:
  Closure(const Frame* globals, std::vector<const Frame*> frames);

  Mem search(std::string name) const;
  Closure with_frame(const Frame* frame) const;
  Mem search_global(std::string name) const;

  private:
  const Frame* globals;
  std::vector<const Frame*> frames;
};
}
