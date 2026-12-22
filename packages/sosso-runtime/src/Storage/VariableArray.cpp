#include "VariableArray.h"
#include "../CinderblockException.h"
#include "../MemPool/Register.h"
#include "Variable.h"

namespace Storage {
VariableArray::VariableArray(std::vector<Variable>* values)
{
  this->values = values;
  MemPool::reference(values);
}

VariableArray::~VariableArray()
{
  MemPool::unreference(this->values);
}

VariableArray::VariableArray(val value)
{
  if (!value.isArray()) {
    throw CinderblockException("Value not array");
  }

  this->values = new std::vector<Variable>();
  MemPool::reference(this->values);
  for (const auto& v : vecFromJSArray<val>(value)) {
    this->values->push_back(Variable::Parse(v));
  }
}

val VariableArray::raw() const
{
  auto vec = std::vector<val>();
  for (const auto& value : *this->values) {
    vec.push_back(value.raw());
  }

  auto result = val::object();
  result.set("type", this->get_type_name());
  result.set("data", val::array(vec));

  return result;
}

const std::vector<Variable>& VariableArray::get_values() const
{
  return *this->values;
}
}
