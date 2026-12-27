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

const Variable* VariablePrimitiveBool::operate_and(const Variable* right) const
{
  return new VariablePrimitiveBool(this->value && right->get_bool());
}

const Variable* VariablePrimitiveBool::operate_equals(const Variable* right) const
{
  return new VariablePrimitiveBool(this->value == right->get_bool());
}

const Variable* VariablePrimitiveBool::operate_not_equals(const Variable* right) const
{
  return new VariablePrimitiveBool(this->value != right->get_bool());
}

const Variable* VariablePrimitiveBool::operate_or(const Variable* right) const
{
  return new VariablePrimitiveBool(this->value || right->get_bool());
}
}
