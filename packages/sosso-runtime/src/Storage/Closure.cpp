#include "Closure.h"
#include "CinderblockException.h"

namespace Storage {
Closure::Closure(Frame globals, std::vector<Frame> frames)
  : globals(globals)
  , frames(frames)
{
}

Mem Closure::search(std::string name) const
{
  for (const auto& frame : this->frames) {
    auto possible = frame.search(name);
    if (!possible.is_empty()) {
      return possible;
    }
  }

  throw CinderblockException("Variable not resolved");
}

Closure Closure::with_frame(Frame frame) const
{
  auto input = std::vector<Frame>();
  input.push_back(frame);

  for (const auto& frame : this->frames) {
    input.push_back(frame);
  }

  return Closure(this->globals, input);
}

void Closure::add_variable(std::string name, Mem value)
{
  auto frame = &this->frames[this->frames.size() - 1];
  frame->add_variable(name, value);
}

Mem Closure::search_global(std::string name) const
{
  auto possible = this->globals.search(name);
  if (!possible.is_empty()) {
    return possible;
  }

  throw CinderblockException("Global not resolved");
}
}
