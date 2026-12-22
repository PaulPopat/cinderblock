#include "ArrayAdd.h"
#include "../Storage/VariableArray.h"

namespace Binary {
ArrayAdd::ArrayAdd(Binary& binary)
  : left(Instruction::Parse(binary))
  , right(Instruction::Parse(binary))
{
}

Variable ArrayAdd::resolve(const Closure& closure) const
{
  auto raw_left = this->left.resolve(closure);
  auto raw_right = this->right.resolve(closure);

  auto result = new std::vector<Variable>();
  if (raw_left.get_type_name() == VariableArray::TypeName) {
    for (auto var : VariableArray::FromVariable(raw_left)->get_values()) {
      result->push_back(var);
    }
  } else {
    result->push_back(raw_left);
  }

  if (raw_right.get_type_name() == VariableArray::TypeName) {
    for (auto var : VariableArray::FromVariable(raw_right)->get_values()) {
      result->push_back(var);
    }
  } else {
    result->push_back(raw_right);
  }

  return VariableArray(result);
}
}
