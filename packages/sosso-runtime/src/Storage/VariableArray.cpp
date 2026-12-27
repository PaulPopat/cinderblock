#include "VariableArray.h"
#include "CinderblockException.h"
#include "Variable.h"

namespace Storage {
VariableArray::VariableArray(const std::vector<Mem>& values)
{
  this->values = values;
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
