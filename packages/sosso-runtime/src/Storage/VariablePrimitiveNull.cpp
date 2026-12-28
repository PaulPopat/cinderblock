#include "VariablePrimitiveNull.h"
#include "CinderblockException.h"
#include "VariablePrimitiveBool.h"

namespace Storage {
VariablePrimitiveNull::VariablePrimitiveNull()
{
}

std::string VariablePrimitiveNull::serialise() const
{
  return "null";
}

bool VariablePrimitiveNull::is_null() const
{
  return true;
}

std::shared_ptr<const Variable> VariablePrimitiveNull::operate_equals(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(right->is_null());
}

std::shared_ptr<const Variable> VariablePrimitiveNull::operate_not_equals(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(right->is_null());
}

std::map<std::string, std::shared_ptr<const Variable>> VariablePrimitiveNull::get_struct() const
{
  return std::map<std::string, std::shared_ptr<const Variable>>();
}
}
