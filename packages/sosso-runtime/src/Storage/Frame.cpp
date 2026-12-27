#include "Frame.h"
#include "VariablePrimitiveNull.h"
#include <string>

namespace Storage {
Frame::Frame()
{
}

Mem Frame::search(std::string name) const
{
  for (const auto& variable : this->data) {

    if (variable.first.compare(name) == 0) {
      return variable.second;
    }
  }

  return Mem::Empty();
}

void Frame::add_variable(std::string name, Mem value)
{
  this->data[name] = value;
}

void Frame::merge(const Frame& input)
{
  for (const auto& variable : input.data) {
    this->add_variable(variable.first, variable.second);
  }
}

}
