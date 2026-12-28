#include "VariablePrimitiveBool.h"

namespace Storage {
VariablePrimitiveBool::VariablePrimitiveBool(bool value)
{
  this->value = value;
}

bool VariablePrimitiveBool::is_bool() const
{
  return true;
}

bool VariablePrimitiveBool::get_bool() const
{
  return this->value;
}

std::string VariablePrimitiveBool::serialise() const
{
  return this->value ? "true" : "false";
}

std::shared_ptr<const Variable> VariablePrimitiveBool::operate_and(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value && right->get_bool());
}

std::shared_ptr<const Variable> VariablePrimitiveBool::operate_equals(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value == right->get_bool());
}

std::shared_ptr<const Variable> VariablePrimitiveBool::operate_not_equals(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value != right->get_bool());
}

std::shared_ptr<const Variable> VariablePrimitiveBool::operate_or(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->value || right->get_bool());
}
}
