#include "VariablePrimitiveString.h"
#include "../MemPool/Register.h"
#include "VariablePrimitiveBool.h"
#include "VariablePrimitiveNull.h"
#include "VariableTuple.h"

namespace Storage {
VariablePrimitiveString::VariablePrimitiveString(char* value)
{
  MemPool::reference(value);
  this->value = value;
}

VariablePrimitiveString::VariablePrimitiveString(val value)
{
  auto val = value.as<std::string>();
  this->value = new char[val.length()]();
  std::strcpy(this->value, val.c_str());
  MemPool::reference(this->value);
}

VariablePrimitiveString::~VariablePrimitiveString()
{
  MemPool::unreference(this->value);
}

val VariablePrimitiveString::raw() const
{
  auto result = val::object();
  result.set("type", this->get_type_name());
  result.set("data", val(this->get_string()));

  return result;
}

std::string VariablePrimitiveString::get_value() const
{
  return std::string(this->value);
}

std::string VariablePrimitiveString::get_string() const
{
  return std::string(this->value);
}

Variable VariablePrimitiveString::operate_add(const Variable& right) const
{
  auto str = this->get_value().append(right.get_string());
  auto input = new char[str.length()]();
  std::strcpy(input, str.c_str());

  return VariablePrimitiveString(input);
}

Variable VariablePrimitiveString::operate_in(const Variable& right) const
{
  return VariablePrimitiveBool(
    VariableTuple::FromVariable(right)
      ->get(this->value)
      .get_type_name()
    != VariablePrimitiveNull::TypeName
  );
}

Variable VariablePrimitiveString::operate_equals(const Variable& right) const
{
  return VariablePrimitiveBool(this->get_string().compare(right.get_string()) == 0);
}

Variable VariablePrimitiveString::operate_not_equals(const Variable& right) const
{
  return VariablePrimitiveBool(this->get_string().compare(right.get_string()) != 0);
}
}
