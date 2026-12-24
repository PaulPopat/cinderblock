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

VariableTuple::VariableTuple(val value)
{
  for (const auto& pair : vecFromJSArray<val>(value)) {
    this->value[pair["name"].as<std::string>()] = Mem::From(pair["value"]);
  }
}

const Variable* VariableTuple::merge(const Variable* input) const
{
  auto data = std::map<std::string, Mem>();
  for (const auto& part : this->value) {
    data[part.first] = part.second;
  }

  for (const auto& part : input->get_struct()) {
    data[part.first] = Mem::FromRaw(part.second);
  }

  return new VariableTuple(data);
}

val VariableTuple::raw() const
{
  auto vec = std::vector<val>();

  for (const auto& part : this->value) {
    auto input = val::object();
    input.set("name", part.first);
    input.set("value", part.second.raw());
    vec.push_back(input);
  }

  auto result = val::object();
  result.set("type", 10);
  result.set("data", val::array(vec));

  return result;
}

bool VariableTuple::is_tuple() const
{
  return true;
}

std::map<std::string, const Variable*> VariableTuple::get_struct() const
{
  auto result = std::map<std::string, const Variable*>();
  for (const auto& data : this->value) {
    result[data.first] = data.second.get_var();
  }

  return result;
}

const Variable* VariableTuple::operate_access(const Variable* right) const
{
  auto comparitor = right->get_string();
  for (const auto& part : this->value) {
    if (part.first.compare(comparitor) == 0) {
      return part.second.get_var();
    }
  }

  return new VariablePrimitiveNull();
}

const Variable* VariableTuple::operate_pipe(const Variable* right) const
{
  if (right->is_pipeable()) {
    return right->operate_invoke(this);
  }

  return this->merge(right);
}

const Variable* VariableTuple::operate_partial_pipe(const Variable* right) const
{

  return new VariablePipeable(
    [this, right](const Variable* args) {
      return right->operate_invoke(this->merge(args));
    },
    false
  );
}
}
