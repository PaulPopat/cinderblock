#pragma once

#include <functional>
#include <map>
#include <string>
#include <vector>

namespace Storage {
class Variable {
  public:
  virtual ~Variable() { }

  virtual std::string serialise() const;

  virtual bool is_array() const;
  virtual bool is_pipeable() const;
  virtual bool is_bool() const;
  virtual bool is_char() const;
  virtual bool is_double() const;
  virtual bool is_float() const;
  virtual bool is_int() const;
  virtual bool is_long() const;
  virtual bool is_null() const;
  virtual bool is_string() const;
  virtual bool is_tuple() const;

  virtual bool get_bool() const;
  virtual char get_char() const;
  virtual int get_int() const;
  virtual long long get_long() const;
  virtual float get_float() const;
  virtual double get_double() const;
  virtual std::string get_string() const;
  virtual std::vector<std::shared_ptr<const Variable>> get_array() const;
  virtual std::map<std::string, std::shared_ptr<const Variable>> get_struct() const;
  virtual bool get_no_args() const;

  virtual std::shared_ptr<const Variable> operate_access(std::shared_ptr<const Variable> right) const;
  virtual std::shared_ptr<const Variable> operate_add(std::shared_ptr<const Variable> right) const;
  virtual std::shared_ptr<const Variable> operate_and(std::shared_ptr<const Variable> right) const;
  virtual std::shared_ptr<const Variable> operate_divide(std::shared_ptr<const Variable> right) const;
  virtual std::shared_ptr<const Variable> operate_equals(std::shared_ptr<const Variable> right) const;
  virtual std::shared_ptr<const Variable> operate_greater_than(std::shared_ptr<const Variable> right) const;
  virtual std::shared_ptr<const Variable> operate_greater_than_or_equal_to(std::shared_ptr<const Variable> right) const;
  virtual std::shared_ptr<const Variable> operate_in(std::shared_ptr<const Variable> right) const;
  virtual std::shared_ptr<const Variable> operate_less_than(std::shared_ptr<const Variable> right) const;
  virtual std::shared_ptr<const Variable> operate_less_than_or_equal_to(std::shared_ptr<const Variable> right) const;
  virtual std::shared_ptr<const Variable> operate_multiply(std::shared_ptr<const Variable> right) const;
  virtual std::shared_ptr<const Variable> operate_not_equals(std::shared_ptr<const Variable> right) const;
  virtual std::shared_ptr<const Variable> operate_or(std::shared_ptr<const Variable> right) const;
  virtual std::shared_ptr<const Variable> operate_invoke(std::shared_ptr<const Variable> left) const;
  virtual std::shared_ptr<const Variable> operate_pipe(std::shared_ptr<const Variable> right) const;
  virtual std::shared_ptr<const Variable> operate_partial_pipe(std::shared_ptr<const Variable> right) const;
  virtual std::shared_ptr<const Variable> operate_subtract(std::shared_ptr<const Variable> right) const;
  virtual std::shared_ptr<const Variable> operate_modulo(std::shared_ptr<const Variable> right) const;
};
}
