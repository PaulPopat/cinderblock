#include "Closure.h"
#include "CinderblockException.h"

namespace Storage {
Closure::Closure(const Frame* globals, std::vector<const Frame*> frames)
  : globals(globals)
  , frames(frames)
{
}

Mem Closure::search(std::string name) const
{
  for (const auto& frame : this->frames) {
    auto possible = frame->search(name);
    if (!possible.is_empty()) {
      return possible;
    }
  }

  throw CinderblockException("Variable not resolved");
}

Closure Closure::with_frame(const Frame* frame) const
{
  auto input = std::vector<const Frame*>();
  input.push_back(frame);

  for (const auto& frame : this->frames) {
    input.push_back(frame);
  }

  return Closure(this->globals, input);
}

Mem Closure::search_global(std::string name) const
{
  auto possible = this->globals->search(name);
  if (!possible.is_empty()) {
    return possible;
  }

  throw CinderblockException("Global not resolved");
}
}
