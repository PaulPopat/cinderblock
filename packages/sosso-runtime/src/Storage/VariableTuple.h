#pragma once

#include "Mem.h"
#include "Variable.h"
#include <map>

namespace Storage {
class VariableTuple : public Variable {
  public:
  const static char TypeName = 10;
  VariableTuple();
  VariableTuple(std::map<std::string, Mem> value);
  VariableTuple(val value);

  val raw() const;
  bool is_tuple() const;

  std::map<std::string, const Variable*> get_struct() const;

  const Variable* operate_access(const Variable* right) const;
  const Variable* operate_pipe(const Variable* right) const;
  const Variable* operate_partial_pipe(const Variable* right) const;

  private:
  const Variable* merge(const Variable* input) const;

  std::map<std::string, Mem> value;
};
}
