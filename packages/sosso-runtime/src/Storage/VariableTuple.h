#pragma once

#include "Mem.h"
#include "Variable.h"
#include <map>

namespace Storage {
class VariableTuple : public Variable, public std::enable_shared_from_this<VariableTuple> {
  public:
  const static char TypeName = 10;
  VariableTuple();
  VariableTuple(std::map<std::string, Mem> value);

  std::string serialise() const;
  bool is_tuple() const;

  std::map<std::string, std::shared_ptr<const Variable>> get_struct() const;

  std::shared_ptr<const Variable> operate_access(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_pipe(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_partial_pipe(std::shared_ptr<const Variable> right) const;

  private:
  std::shared_ptr<const Variable> merge(std::shared_ptr<const Variable> input) const;

  std::map<std::string, Mem> value;
};
}
