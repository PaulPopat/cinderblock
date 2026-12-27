#include "VariablePrimitiveNull.h"
#include "CinderblockException.h"
#include "VariablePrimitiveBool.h"

namespace Storage {
VariablePrimitiveNull::VariablePrimitiveNull()
{
}

bool VariablePrimitiveNull::is_null() const
{
  return true;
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
