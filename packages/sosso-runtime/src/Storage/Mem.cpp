#include "Mem.h"
#include "CinderblockException.h"
#include "VariableArray.h"
#include "VariablePipeable.h"
#include "VariablePrimitiveBool.h"
#include "VariablePrimitiveChar.h"
#include "VariablePrimitiveDouble.h"
#include "VariablePrimitiveFloat.h"
#include "VariablePrimitiveInt.h"
#include "VariablePrimitiveLong.h"
#include "VariablePrimitiveNull.h"
#include "VariablePrimitiveString.h"
#include "VariableTuple.h"

namespace Storage {
Mem Mem::FromRaw(std::shared_ptr<const Variable> var)
{
  return Mem(var);
}

Mem Mem::FromBool(bool val)
{
  return Mem(std::make_shared<const VariablePrimitiveBool>(val));
}

Mem Mem::FromChar(char val)
{
  return Mem(std::make_shared<const VariablePrimitiveChar>(val));
}

Mem Mem::FromDouble(double val)
{
  return Mem(std::make_shared<const VariablePrimitiveDouble>(val));
}

Mem Mem::FromFloat(float val)
{
  return Mem(std::make_shared<const VariablePrimitiveFloat>(val));
}

Mem Mem::FromInt(int val)
{
  return Mem(std::make_shared<const VariablePrimitiveInt>(val));
}

Mem Mem::FromLong(long long val)
{
  return Mem(std::make_shared<const VariablePrimitiveLong>(val));
}

Mem Mem::FromString(std::string val)
{
  auto input = new char[val.size() + 1]();
  std::strcpy(input, val.c_str());
  return Mem(std::make_shared<const VariablePrimitiveString>(input));
}

Mem Mem::FromArray(std::vector<Mem> val)
{
  return Mem(std::make_shared<const VariableArray>(val));
}

Mem Mem::FromTuple(std::map<std::string, Mem> val)
{
  return Mem(std::make_shared<const VariableTuple>(val));
}

Mem Mem::FromPipeable(std::function<Mem(const Mem&)> val, bool no_args)
{
  auto result = [val](std::shared_ptr<const Variable> args) {
    return val(Mem::FromRaw(args)).var;
  };

  return Mem(std::make_shared<const VariablePipeable>(result, no_args));
}

Mem Mem::Null()
{
  return Mem(std::make_shared<const VariablePrimitiveNull>());
}

Mem Mem::Empty()
{
  return Mem(nullptr);
}

Mem::Mem()
{
  this->var = nullptr;
}

Mem::Mem(const Mem& sub)
{
  this->var = sub.var;
}

std::string Mem::serialise() const
{
  if (this->is_empty()) {
    return "";
  }

  return this->var->serialise();
}

bool Mem::is_null() const
{
  return this->var->is_null();
}

bool Mem::is_string() const
{
  return this->var->is_string();
}

bool Mem::is_tuple() const
{
  return this->var->is_tuple();
}

bool Mem::is_array() const
{
  return this->var->is_array();
}

bool Mem::is_pipeable() const
{
  return this->var->is_pipeable();
}

bool Mem::is_bool() const
{
  return this->var->is_bool();
}

bool Mem::is_char() const
{
  return this->var->is_char();
}

bool Mem::is_double() const
{
  return this->var->is_double();
}

bool Mem::is_float() const
{
  return this->var->is_float();
}

bool Mem::is_int() const
{
  return this->var->is_int();
}

bool Mem::is_long() const
{
  return this->var->is_long();
}

bool Mem::is_empty() const
{
  return this->var == nullptr;
}

bool Mem::get_bool() const
{
  return this->var->get_bool();
}

char Mem::get_char() const
{
  return this->var->get_char();
}

int Mem::get_int() const
{
  return this->var->get_int();
}

long long Mem::get_long() const
{
  return this->var->get_long();
}

float Mem::get_float() const
{
  return this->var->get_float();
}

double Mem::get_double() const
{
  return this->var->get_double();
}

std::string Mem::get_string() const
{
  return this->var->get_string();
}

std::vector<Mem> Mem::get_array() const
{
  auto result = std::vector<Mem>();
  auto arr = this->var->get_array();
  if (arr.size() == 0) {
    result.push_back(this->var);
  }

  for (const auto entry : this->var->get_array()) {
    result.push_back(Mem::FromRaw(entry));
  }

  return result;
}

std::map<std::string, Mem> Mem::get_struct() const
{
  auto result = std::map<std::string, Mem>();
  for (const auto entry : this->var->get_struct()) {
    result[entry.first] = Mem::FromRaw(entry.second);
  }

  return result;
}

bool Mem::get_no_args() const
{
  return this->var->get_no_args();
}

std::shared_ptr<const Variable> Mem::get_var() const
{
  return this->var;
}

Mem Mem::operate_access(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_access(right.get_var()));
}

Mem Mem::operate_add(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_add(right.get_var()));
}

Mem Mem::operate_and(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_and(right.get_var()));
}

Mem Mem::operate_divide(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_divide(right.get_var()));
}

Mem Mem::operate_equals(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_equals(right.get_var()));
}

Mem Mem::operate_greater_than(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_greater_than(right.get_var()));
}

Mem Mem::operate_greater_than_or_equal_to(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_greater_than_or_equal_to(right.get_var()));
}

Mem Mem::operate_in(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_in(right.get_var()));
}

Mem Mem::operate_less_than(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_less_than(right.get_var()));
}

Mem Mem::operate_less_than_or_equal_to(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_less_than_or_equal_to(right.get_var()));
}

Mem Mem::operate_multiply(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_multiply(right.get_var()));
}

Mem Mem::operate_not_equals(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_not_equals(right.get_var()));
}

Mem Mem::operate_or(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_or(right.get_var()));
}

Mem Mem::operate_invoke(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_invoke(right.get_var()));
}

Mem Mem::operate_pipe(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_pipe(right.get_var()));
}

Mem Mem::operate_partial_pipe(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_partial_pipe(right.get_var()));
}

Mem Mem::operate_subtract(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_subtract(right.get_var()));
}

Mem Mem::operate_modulo(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_modulo(right.get_var()));
}

Mem::Mem(std::shared_ptr<const Variable> var)
{
  this->var = var;
}
}
