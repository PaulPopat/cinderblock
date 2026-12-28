#include "VariablePrimitiveInt.h"
#include "VariablePrimitiveBool.h"

namespace Storage {
VariablePrimitiveInt::VariablePrimitiveInt(int value)
{
  this->value = value;
}

std::string VariablePrimitiveInt::serialise() const
{
  return std::string(std::to_string(this->value));
}

bool VariablePrimitiveInt::is_int() const
{
  return true;
}

char VariablePrimitiveInt::get_char() const
{
  return this->value;
}

int VariablePrimitiveInt::get_int() const
{
  return this->value;
}

long long VariablePrimitiveInt::get_long() const
{
  return this->value;
}

float VariablePrimitiveInt::get_float() const
{
  return this->value;
}

double VariablePrimitiveInt::get_double() const
{
  return this->value;
}

std::shared_ptr<const Variable> VariablePrimitiveInt::operate_add(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveInt>(this->value + right->get_int());
}

std::shared_ptr<const Variable> VariablePrimitiveInt::operate_divide(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveInt>(this->value / right->get_int());
}

std::shared_ptr<const Variable> VariablePrimitiveInt::operate_equals(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value == right->get_int());
}

std::shared_ptr<const Variable> VariablePrimitiveInt::operate_greater_than(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value > right->get_int());
}

std::shared_ptr<const Variable> VariablePrimitiveInt::operate_greater_than_or_equal_to(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value >= right->get_int());
}

std::shared_ptr<const Variable> VariablePrimitiveInt::operate_less_than(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value < right->get_int());
}

std::shared_ptr<const Variable> VariablePrimitiveInt::operate_less_than_or_equal_to(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value <= right->get_int());
}

std::shared_ptr<const Variable> VariablePrimitiveInt::operate_multiply(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveInt>(this->value * right->get_int());
}

std::shared_ptr<const Variable> VariablePrimitiveInt::operate_not_equals(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value != right->get_int());
}

std::shared_ptr<const Variable> VariablePrimitiveInt::operate_subtract(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveInt>(this->value - right->get_int());
}

std::shared_ptr<const Variable> VariablePrimitiveInt::operate_modulo(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveInt>(this->value % right->get_int());
}
}
