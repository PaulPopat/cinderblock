#include "VariableArray.h"
#include "CinderblockException.h"
#include "Variable.h"

namespace Storage {
VariableArray::VariableArray(const std::vector<Mem>& values)
{
  this->values = values;
}

std::vector<std::shared_ptr<const Variable>> VariableArray::get_array() const
{
  auto result = std::vector<std::shared_ptr<const Variable>>();
  for (const auto& item : this->values) {
    result.push_back(item.get_var());
  }

  return result;
}

bool VariableArray::is_array() const
{
  return true;
}

std::string VariableArray::serialise() const
{
  std::string result = "[";

  for (const auto & value : this->values) {
    result += value.serialise();
    result += ",";
  }

  result.pop_back();
  result += "]";

  return result;
}
}
