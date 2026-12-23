#include "VariableArray.h"
#include "CinderblockException.h"
#include "Variable.h"

namespace Storage {
VariableArray::VariableArray(const std::vector<Mem>& values)
{
  this->values = values;
}

VariableArray::VariableArray(val value)
{
  if (!value.isArray()) {
    throw CinderblockException("Value not array");
  }

  for (const auto& v : vecFromJSArray<val>(value)) {
    this->values.push_back(Mem::From(v));
  }
}

val VariableArray::raw() const
{
  auto vec = std::vector<val>();
  for (const auto& value : this->values) {
    vec.push_back(value.raw());
  }

  auto result = val::object();
  result.set("type", VariableArray::TypeName);
  result.set("data", val::array(vec));

  return result;
}

std::vector<const Variable*> VariableArray::get_array() const
{
  auto result = std::vector<const Variable*>();
  for (const auto& item : this->values) {
    result.push_back(item.get_var());
  }

  return result;
}

bool VariableArray::is_array() const
{
  return true;
}
}
