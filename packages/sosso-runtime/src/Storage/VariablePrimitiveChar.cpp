#include "VariablePrimitiveChar.h"
#include "VariablePrimitiveBool.h"

namespace Storage {
VariablePrimitiveChar::VariablePrimitiveChar(char value)
{
  this->value = value;
}

std::string VariablePrimitiveChar::serialise() const
{
  auto result = std::string("\"");
  if (this->value == '"') {
    result += "\\\"";
  } else {
    result += this->value;
  }

  result += "\"";

  return result;
}

bool VariablePrimitiveChar::is_char() const
{
  return true;
}

char VariablePrimitiveChar::get_char() const
{
  return this->value;
}

int VariablePrimitiveChar::get_int() const
{
  return this->value;
}

long long VariablePrimitiveChar::get_long() const
{
  return this->value;
}

float VariablePrimitiveChar::get_float() const
{
  return this->value;
}

double VariablePrimitiveChar::get_double() const
{
  return this->value;
}

std::shared_ptr<const Variable> VariablePrimitiveChar::operate_add(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveChar>(this->value + right->get_char());
}

std::shared_ptr<const Variable> VariablePrimitiveChar::operate_divide(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveChar>(this->value / right->get_char());
}

std::shared_ptr<const Variable> VariablePrimitiveChar::operate_equals(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value == right->get_char());
}

std::shared_ptr<const Variable> VariablePrimitiveChar::operate_greater_than(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value > right->get_char());
}

std::shared_ptr<const Variable> VariablePrimitiveChar::operate_greater_than_or_equal_to(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value >= right->get_char());
}

std::shared_ptr<const Variable> VariablePrimitiveChar::operate_less_than(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value < right->get_char());
}

std::shared_ptr<const Variable> VariablePrimitiveChar::operate_less_than_or_equal_to(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value <= right->get_char());
}

std::shared_ptr<const Variable> VariablePrimitiveChar::operate_multiply(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveChar>(this->value * right->get_char());
}

std::shared_ptr<const Variable> VariablePrimitiveChar::operate_not_equals(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value != right->get_char());
}

std::shared_ptr<const Variable> VariablePrimitiveChar::operate_modulo(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveChar>(this->value % right->get_char());
}

std::shared_ptr<const Variable> VariablePrimitiveChar::operate_subtract(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveChar>(this->value - right->get_char());
}
}
