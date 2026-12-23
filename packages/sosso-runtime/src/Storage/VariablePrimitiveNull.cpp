#include "VariablePrimitiveNull.h"
#include "CinderblockException.h"
#include "VariablePrimitiveBool.h"

namespace Storage {
VariablePrimitiveNull::VariablePrimitiveNull()
{
}

VariablePrimitiveNull::VariablePrimitiveNull(val value)
{
  if (!value.isNull()) {
    throw CinderblockException("Null expected");
  }
}

bool VariablePrimitiveNull::is_null() const
{
  return true;
}

val VariablePrimitiveNull::raw() const
{
  auto result = val::object();
  result.set("type", VariablePrimitiveNull::TypeName);
  result.set("data", val::null());

  return result;
}

const Variable* VariablePrimitiveNull::operate_equals(const Variable* right) const
{
  return new VariablePrimitiveBool(right->is_null());
}

const Variable* VariablePrimitiveNull::operate_not_equals(const Variable* right) const
{
  return new VariablePrimitiveBool(right->is_null());
}

std::map<std::string, const Variable*> VariablePrimitiveNull::get_struct() const
{
  return std::map<std::string, const Variable*>();
}
}
