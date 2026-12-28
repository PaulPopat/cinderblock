#include "VariablePrimitiveDouble.h"
#include "VariablePrimitiveBool.h"

namespace Storage {
VariablePrimitiveDouble::VariablePrimitiveDouble(double value)
{
  this->value = value;
}

std::string VariablePrimitiveDouble::serialise() const
{
  return std::string(std::to_string(this->value));
}

bool VariablePrimitiveDouble::is_double() const
{
  return true;
}

char VariablePrimitiveDouble::get_char() const
{
  return this->value;
}

int VariablePrimitiveDouble::get_int() const
{
  return this->value;
}

long long VariablePrimitiveDouble::get_long() const
{
  return this->value;
}

float VariablePrimitiveDouble::get_float() const
{
  return this->value;
}

double VariablePrimitiveDouble::get_double() const
{
  return this->value;
}

std::shared_ptr<const Variable> VariablePrimitiveDouble::operate_add(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveDouble>(this->value + right->get_double());
}

std::shared_ptr<const Variable> VariablePrimitiveDouble::operate_divide(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveDouble>(this->value / right->get_double());
}

std::shared_ptr<const Variable> VariablePrimitiveDouble::operate_equals(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value == right->get_double());
}

std::shared_ptr<const Variable> VariablePrimitiveDouble::operate_greater_than(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value > right->get_double());
}

std::shared_ptr<const Variable> VariablePrimitiveDouble::operate_greater_than_or_equal_to(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value >= right->get_double());
}

std::shared_ptr<const Variable> VariablePrimitiveDouble::operate_less_than(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value < right->get_double());
}

std::shared_ptr<const Variable> VariablePrimitiveDouble::operate_less_than_or_equal_to(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value <= right->get_double());
}

std::shared_ptr<const Variable> VariablePrimitiveDouble::operate_multiply(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveDouble>(this->value * right->get_double());
}

std::shared_ptr<const Variable> VariablePrimitiveDouble::operate_not_equals(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value != right->get_double());
}

std::shared_ptr<const Variable> VariablePrimitiveDouble::operate_subtract(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveDouble>(this->value - right->get_double());
}
}
