#pragma once

#include <emscripten/val.h>
#include <functional>
#include <map>
#include <vector>

using namespace emscripten;

namespace Storage {
class Variable {
  public:
  virtual ~Variable() { }
  virtual val raw() const;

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
  virtual std::vector<const Variable*> get_array() const;
  virtual std::map<std::string, const Variable*> get_struct() const;
  virtual bool get_no_args() const;

  virtual const Variable* operate_access(const Variable* right) const;
  virtual const Variable* operate_add(const Variable* right) const;
  virtual const Variable* operate_and(const Variable* right) const;
  virtual const Variable* operate_divide(const Variable* right) const;
  virtual const Variable* operate_equals(const Variable* right) const;
  virtual const Variable* operate_greater_than(const Variable* right) const;
  virtual const Variable* operate_greater_than_or_equal_to(const Variable* right) const;
  virtual const Variable* operate_in(const Variable* right) const;
  virtual const Variable* operate_less_than(const Variable* right) const;
  virtual const Variable* operate_less_than_or_equal_to(const Variable* right) const;
  virtual const Variable* operate_multiply(const Variable* right) const;
  virtual const Variable* operate_not_equals(const Variable* right) const;
  virtual const Variable* operate_or(const Variable* right) const;
  virtual const Variable* operate_invoke(const Variable* left) const;
  virtual const Variable* operate_pipe(const Variable* right) const;
  virtual const Variable* operate_partial_pipe(const Variable* right) const;
  virtual const Variable* operate_subtract(const Variable* right) const;
  virtual const Variable* operate_modulo(const Variable* right) const;
};
}
