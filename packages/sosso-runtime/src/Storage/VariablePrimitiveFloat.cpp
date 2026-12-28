#include "VariablePrimitiveFloat.h"
#include "VariablePrimitiveBool.h"

namespace Storage {
VariablePrimitiveFloat::VariablePrimitiveFloat(float value)
{
  this->value = value;
}

std::string VariablePrimitiveFloat::serialise() const
{
  return std::string(std::to_string(this->value));
}

bool VariablePrimitiveFloat::is_float() const
{
  return true;
}

char VariablePrimitiveFloat::get_char() const
{
  return this->value;
}

int VariablePrimitiveFloat::get_int() const
{
  return this->value;
}

long long VariablePrimitiveFloat::get_long() const
{
  return this->value;
}

float VariablePrimitiveFloat::get_float() const
{
  return this->value;
}

double VariablePrimitiveFloat::get_double() const
{
  return this->value;
}

std::shared_ptr<const Variable> VariablePrimitiveFloat::operate_add(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveFloat>(this->value + right->get_float());
}

std::shared_ptr<const Variable> VariablePrimitiveFloat::operate_divide(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveFloat>(this->value / right->get_float());
}

std::shared_ptr<const Variable> VariablePrimitiveFloat::operate_equals(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value == right->get_float());
}

std::shared_ptr<const Variable> VariablePrimitiveFloat::operate_greater_than(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value > right->get_float());
}

std::shared_ptr<const Variable> VariablePrimitiveFloat::operate_greater_than_or_equal_to(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value >= right->get_float());
}

std::shared_ptr<const Variable> VariablePrimitiveFloat::operate_less_than(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value < right->get_float());
}

std::shared_ptr<const Variable> VariablePrimitiveFloat::operate_less_than_or_equal_to(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value <= right->get_float());
}

std::shared_ptr<const Variable> VariablePrimitiveFloat::operate_multiply(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveFloat>(this->value * right->get_float());
}

std::shared_ptr<const Variable> VariablePrimitiveFloat::operate_not_equals(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value != right->get_float());
}

std::shared_ptr<const Variable> VariablePrimitiveFloat::operate_subtract(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveFloat>(this->value - right->get_float());
}
}
