#include "VariableTuple.h"
#include "CinderblockException.h"
#include "VariablePipeable.h"
#include "VariablePrimitiveNull.h"
#include <string>

namespace Storage {
VariableTuple::VariableTuple()
{
}

VariableTuple::VariableTuple(std::map<std::string, Mem> value)
{
  this->value = value;
}

std::shared_ptr<const Variable> VariableTuple::merge(std::shared_ptr<const Variable> input) const
{
  auto data = std::map<std::string, Mem>();
  for (const auto& part : this->value) {
    data[part.first] = part.second;
  }

  for (const auto& part : input->get_struct()) {
    data[part.first] = Mem::FromRaw(part.second);
  }

  return std::make_shared<const VariableTuple>(data);
}

std::string VariableTuple::serialise() const
{
  std::string result = "{";

  for (const auto& val : this->value) {
    result += '"';
    for (const auto& character : val.first) {
      if (character == '"') {
        result += "\\\"";
      } else {
        result += character;
      }
    }

    result += '"';
    result += ':';

    result += val.second.serialise();
    result += ",";
  }

  result.pop_back();
  result += "}";

  return result;
}

bool VariableTuple::is_tuple() const
{
  return true;
}

std::map<std::string, std::shared_ptr<const Variable>> VariableTuple::get_struct() const
{
  auto result = std::map<std::string, std::shared_ptr<const Variable>>();
  for (const auto& data : this->value) {
    result[data.first] = data.second.get_var();
  }

  return result;
}

std::shared_ptr<const Variable> VariableTuple::operate_access(std::shared_ptr<const Variable> right) const
{
  auto comparitor = right->get_string();
  for (const auto& part : this->value) {
    if (part.first.compare(comparitor) == 0) {
      return part.second.get_var();
    }
  }

  return std::make_shared<const VariablePrimitiveNull>();
}

std::shared_ptr<const Variable> VariableTuple::operate_pipe(std::shared_ptr<const Variable> right) const
{
  if (right->is_pipeable()) {
    return right->operate_invoke(this->shared_from_this());
  }

  return this->merge(right);
}

std::shared_ptr<const Variable> VariableTuple::operate_partial_pipe(std::shared_ptr<const Variable> right) const
{

  return std::make_shared<const VariablePipeable>(
    [this, right](std::shared_ptr<const Variable> args) {
      return right->operate_invoke(this->merge(args));
    },
    false
  );
}
}
