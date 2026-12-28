#include "VariablePrimitiveLong.h"
#include "VariablePrimitiveBool.h"

namespace Storage {
VariablePrimitiveLong::VariablePrimitiveLong(long long value)
{
  this->value = value;
}

std::string VariablePrimitiveLong::serialise() const
{
  return std::string(std::to_string(this->value));
}

bool VariablePrimitiveLong::is_long() const
{
  return true;
}

char VariablePrimitiveLong::get_char() const
{
  return this->value;
}

int VariablePrimitiveLong::get_int() const
{
  return this->value;
}

long long VariablePrimitiveLong::get_long() const
{
  return this->value;
}

float VariablePrimitiveLong::get_float() const
{
  return this->value;
}

double VariablePrimitiveLong::get_double() const
{
  return this->value;
}

std::shared_ptr<const Variable> VariablePrimitiveLong::operate_add(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveLong>(this->value + right->get_long());
}

std::shared_ptr<const Variable> VariablePrimitiveLong::operate_divide(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveLong>(this->value / right->get_long());
}

std::shared_ptr<const Variable> VariablePrimitiveLong::operate_equals(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value == right->get_long());
}

std::shared_ptr<const Variable> VariablePrimitiveLong::operate_greater_than(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value > right->get_long());
}

std::shared_ptr<const Variable> VariablePrimitiveLong::operate_greater_than_or_equal_to(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value >= right->get_long());
}

std::shared_ptr<const Variable> VariablePrimitiveLong::operate_less_than(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value < right->get_long());
}

std::shared_ptr<const Variable> VariablePrimitiveLong::operate_less_than_or_equal_to(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value <= right->get_long());
}

std::shared_ptr<const Variable> VariablePrimitiveLong::operate_multiply(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveLong>(this->value * right->get_long());
}

std::shared_ptr<const Variable> VariablePrimitiveLong::operate_not_equals(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value != right->get_long());
}

std::shared_ptr<const Variable> VariablePrimitiveLong::operate_subtract(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveLong>(this->value - right->get_long());
}

std::shared_ptr<const Variable> VariablePrimitiveLong::operate_modulo(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveLong>(this->value % right->get_long());
}
}
