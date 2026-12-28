#include "VariablePrimitiveString.h"
#include "VariablePrimitiveBool.h"
#include "VariablePrimitiveNull.h"
#include "VariableTuple.h"

namespace Storage {
VariablePrimitiveString::VariablePrimitiveString(char* value)
{
  this->value = value;
}

VariablePrimitiveString::~VariablePrimitiveString()
{
  delete this->value;
}

std::string VariablePrimitiveString::serialise() const
{
  auto result = std::string("\"");
  for (const auto& character : this->get_string()) {
    if (character == '"') {
      result += "\\\"";
    } else {
      result += character;
    }
  }

  result += "\"";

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

std::shared_ptr<const Variable> VariablePrimitiveString::operate_add(std::shared_ptr<const Variable> right) const
{
  auto str = this->get_string().append(right->get_string());
  auto input = new char[str.size() + 1]();
  std::strcpy(input, str.c_str());

  return std::make_shared<const VariablePrimitiveString>(input);
}

std::shared_ptr<const Variable> VariablePrimitiveString::operate_in(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(!right->operate_access(this->shared_from_this())->is_null());
}

std::shared_ptr<const Variable> VariablePrimitiveString::operate_equals(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->get_string().compare(right->get_string()) == 0);
}

std::shared_ptr<const Variable> VariablePrimitiveString::operate_not_equals(std::shared_ptr<const Variable> right) const
{
  return std::make_shared<const VariablePrimitiveBool>(this->get_string().compare(right->get_string()) != 0);
}
}
