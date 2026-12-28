#pragma once

#include "Variable.h"

namespace Storage {
class VariablePrimitiveLong : public Variable {
  public:
  const static char TypeName = 8;
  VariablePrimitiveLong(long long value);

  std::string serialise() const;
  bool is_long() const;

  char get_char() const;
  int get_int() const;
  long long get_long() const;
  float get_float() const;
  double get_double() const;

  std::shared_ptr<const Variable> operate_add(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_divide(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_equals(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_greater_than(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_greater_than_or_equal_to(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_less_than(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_less_than_or_equal_to(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_multiply(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_not_equals(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_subtract(std::shared_ptr<const Variable> right) const;
  std::shared_ptr<const Variable> operate_modulo(std::shared_ptr<const Variable> right) const;

  private:
  long long value;
};
}
