#pragma once

#include "Variable.h"
#include <string>

namespace Storage {
class VariablePrimitiveString : public Variable, public std::enable_shared_from_this<VariablePrimitiveString> {
  public:
  const static char TypeName = 6;
  VariablePrimitiveString(char* value);
  ~VariablePrimitiveString();

  std::string serialise() const;
  bool is_string() const;

  std::string get_string() const;
  std::shared_ptr<const Variable> operate_add(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_in(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_equals(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_not_equals(std::shared_ptr<const Variable> right) const;

  private:
  char* value;
};
}
