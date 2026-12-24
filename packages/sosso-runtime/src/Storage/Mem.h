#pragma once

#include "Variable.h"
#include <emscripten/val.h>

using namespace emscripten;

namespace Storage {
class Mem {
  public:
  static Mem FromRaw(const Variable* var);
  static Mem FromBool(bool val);
  static Mem FromChar(char val);
  static Mem FromDouble(double val);
  static Mem FromFloat(float val);
  static Mem FromInt(int val);
  static Mem FromLong(long long val);
  static Mem FromString(std::string val);
  static Mem FromArray(std::vector<Mem> val);
  static Mem FromTuple(std::map<std::string, Mem> val);
  static Mem FromPipeable(std::function<Mem(const Mem&)> val, bool no_args);
  static Mem From(const val& value);
  static Mem Null();
  static Mem Empty();
  static void Cleanup();

  Mem();
  Mem(const Variable* var);
  Mem(const Mem& mem);
  ~Mem();

  val raw() const;

  bool is_array() const;
  bool is_pipeable() const;
  bool is_bool() const;
  bool is_char() const;
  bool is_double() const;
  bool is_float() const;
  bool is_int() const;
  bool is_long() const;
  bool is_empty() const;
  bool is_null() const;
  bool is_string() const;
  bool is_tuple() const;

  bool get_bool() const;
  char get_char() const;
  int get_int() const;
  long long get_long() const;
  float get_float() const;
  double get_double() const;
  std::string get_string() const;
  std::vector<Mem> get_array() const;
  std::map<std::string, Mem> get_struct() const;
  bool get_no_args() const;

  const Variable* get_var() const;

  Mem operate_access(const Mem& right) const;
  Mem operate_add(const Mem& right) const;
  Mem operate_and(const Mem& right) const;
  Mem operate_divide(const Mem& right) const;
  Mem operate_equals(const Mem& right) const;
  Mem operate_greater_than(const Mem& right) const;
  Mem operate_greater_than_or_equal_to(const Mem& right) const;
  Mem operate_in(const Mem& right) const;
  Mem operate_less_than(const Mem& right) const;
  Mem operate_less_than_or_equal_to(const Mem& right) const;
  Mem operate_multiply(const Mem& right) const;
  Mem operate_not_equals(const Mem& right) const;
  Mem operate_or(const Mem& right) const;
  Mem operate_invoke(const Mem& right) const;
  Mem operate_pipe(const Mem& right) const;
  Mem operate_partial_pipe(const Mem& right) const;
  Mem operate_subtract(const Mem& right) const;
  Mem operate_modulo(const Mem& right) const;

  private:
  void initialise();

  const Variable* var;
};
}
