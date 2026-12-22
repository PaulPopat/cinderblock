#pragma once

#include "Variable.h"
#include <map>

namespace Storage {
class VariableTuple : public Variable {
  public:
  static VariableTuple* FromVariable(const Variable& var)
  {
    if (var.get_type_name() != VariableTuple::TypeName) {
      return nullptr;
    }

    return (VariableTuple*)&var;
  }

  const static char TypeName = 10;
  const char IsType = 10;
  VariableTuple();
  VariableTuple(std::map<std::string, Variable>* value);
  VariableTuple(val value);
  ~VariableTuple();

  const char get_type_name() const
  {
    return VariableTuple::TypeName;
  }

  VariableTuple merge(const VariableTuple& input) const;
  Variable get(std::string name) const;
  val raw() const;
  const std::map<std::string, Variable>& get_parts() const;
  Variable operate_pipe(const Variable& right) const;
  Variable operate_partial_pipe(const Variable& right) const;

  private:
  std::map<std::string, Variable>* value;
};
}
