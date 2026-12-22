#include "VariableTuple.h"
#include "../CinderblockException.h"
#include "../MemPool/Register.h"
#include "VariablePipeable.h"
#include "VariablePrimitiveNull.h"
#include <string>

namespace Storage {
VariableTuple::VariableTuple()
{
}

VariableTuple::VariableTuple(std::map<std::string, Variable>* value)
{
  this->value = value;
  MemPool::reference(value);
}

VariableTuple::VariableTuple(val value)
{
  this->value = new std::map<std::string, Variable>();
  MemPool::reference(this->value);
  for (const auto& pair : vecFromJSArray<val>(value)) {
    this->value[0][pair["name"].as<std::string>()] = Variable::Parse(pair["value"]);
  }
}

VariableTuple::~VariableTuple()
{
  MemPool::unreference(this->value);
}

VariableTuple VariableTuple::merge(const VariableTuple& input) const
{
  auto data = new std::map<std::string, Variable>();
  for (const auto& part : *this->value) {
    data[0][part.first] = part.second;
  }

  for (const auto& part : *input.value) {
    data[0][part.first] = part.second;
  }

  return VariableTuple(data);
}

Variable VariableTuple::get(std::string name) const
{

  for (const auto& part : *this->value) {
    if (part.first.compare(name) == 0) {
      return part.second;
    }
  }

  return VariablePrimitiveNull();
}

val VariableTuple::raw() const
{
  auto vec = std::vector<val>();

  for (const auto& part : *this->value) {
    auto input = val::object();
    input.set("name", part.first);
    input.set("value", part.second.raw());
    vec.push_back(input);
  }

  auto result = val::object();
  result.set("type", this->get_type_name());
  result.set("data", val::array(vec));

  return result;
}

const std::map<std::string, Variable>& VariableTuple::get_parts() const
{
  return *this->value;
}

Variable VariableTuple::operate_pipe(const Variable& right) const
{
  auto pipeable = VariablePipeable::FromVariable(right);
  if (pipeable != nullptr) {
    return pipeable->invoke(*this);
  }

  auto tuple = VariableTuple::FromVariable(right);
  if (tuple != nullptr) {
    return this->merge(*tuple);
  }

  throw CinderblockException("Invalid pipe");
}

Variable VariableTuple::operate_partial_pipe(const Variable& right) const
{
  return VariablePipeable(
    [this, &right](const VariableTuple& args) {
      return VariablePipeable::FromVariable(right)->invoke(this->merge(args));
    },
    false
  );
}
}
