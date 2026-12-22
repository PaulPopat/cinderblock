#include "Frame.h"
#include "VariablePrimitiveNull.h"
#include <string>

namespace Storage {
Frame Frame::From(val data)
{
  auto result = Frame();
  for (const auto& pair : vecFromJSArray<val>(data)) {
    auto name = pair["name"].as<std::string>();
    result.add_variable(name, Variable::Parse(pair["value"]));
  }

  return result;
}

Frame::Frame()
{
}

const Variable* Frame::search(std::string name) const
{
  for (const auto& variable : this->data) {

    if (variable.first.compare(name) == 0) {
      return &variable.second;
    }
  }

  return nullptr;
}

void Frame::add_variable(std::string name, const Variable& value)
{
  this->data[name] = value;
}

void Frame::merge(const Frame input)
{
  for (const auto& variable : input.data) {
    this->add_variable(variable.first, variable.second);
  }
}

val Frame::raw() const
{
  auto result = val::object();

  for (const auto& part : this->data) {
    result.set(part.first, part.second.raw());
  }

  return result;
}
}
