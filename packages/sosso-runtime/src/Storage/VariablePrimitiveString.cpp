#include "VariablePrimitiveString.h"
#include "VariablePrimitiveBool.h"
#include "VariablePrimitiveNull.h"
#include "VariableTuple.h"

namespace Storage {
VariablePrimitiveString::VariablePrimitiveString(char* value)
{
  this->value = value;
}

VariablePrimitiveString::VariablePrimitiveString(val value)
{
  auto val = value.as<std::string>();
  this->value = new char[val.length()]();
  std::strcpy(this->value, val.c_str());
}

VariablePrimitiveString::~VariablePrimitiveString()
{
  delete this->value;
}

val VariablePrimitiveString::raw() const
{
  auto result = val::object();
  result.set("type", VariablePrimitiveString::TypeName);
  result.set("data", val(this->get_string()));

  return result;
}

bool VariablePrimitiveString::is_string() const
{
  return true;
}

std::string VariablePrimitiveString::get_string() const
{
  return std::string(this->value);
}

const Variable* VariablePrimitiveString::operate_add(const Variable* right) const
{
  auto str = this->get_string().append(right->get_string());
  auto input = new char[str.length()]();
  std::strcpy(input, str.c_str());

  return new VariablePrimitiveString(input);
}

const Variable* VariablePrimitiveString::operate_in(const Variable* right) const
{
  return new VariablePrimitiveBool(!right->operate_access(this)->is_null());
}

const Variable* VariablePrimitiveString::operate_equals(const Variable* right) const
{
  return new VariablePrimitiveBool(this->get_string().compare(right->get_string()) == 0);
}

const Variable* VariablePrimitiveString::operate_not_equals(const Variable* right) const
{
  return new VariablePrimitiveBool(this->get_string().compare(right->get_string()) != 0);
}
}
