#include "Closure.h"
#include "../CinderblockException.h"

namespace Storage {
Closure::Closure(Frame* globals, std::vector<Frame*> frames)
{
  this->globals = globals;
  this->frames = frames;
}

Closure::~Closure()
{
  for (const auto &frame : this->pool) {
    delete frame;
  }

  for (const auto &child : this->children) {
    delete child;
  }
}

const Variable* Closure::search(std::string name)
{
  for (const auto& frame : this->frames) {
    auto possible = frame->search(name);
    if (possible != nullptr) {
      return possible;
    }
  }

  throw CinderblockException("Variable not resolved");
}

Closure* Closure::with_frame(Frame* frame)
{
  auto input = std::vector<Frame*>();
  this->pool.push_back(frame);
  input.push_back(frame);

  for (const auto& frame : this->frames) {
    input.push_back(frame);
  }

  auto result = new Closure(this->globals, input);
  this->children.push_back(result);

  return result;
}

Closure* Closure::add_variable(std::string name, const Variable* value)
{
  auto frame = this->frames[this->frames.size() - 1];
  frame->add_variable(name, value);
  return this;
}

const Variable* Closure::add_temp_variable(const Variable* value)
{
  auto frame = this->frames[this->frames.size() - 1];
  frame->add_temp_variable(value);
  return value;
}

const Variable* Closure::search_global(std::string name)
{
  auto possible = this->globals->search(name);
  if (possible != nullptr) {
    return possible;
  }

  throw CinderblockException("Global not resolved");
}
}
