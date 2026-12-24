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

auto mem = std::map<const Variable*, unsigned int>();

Mem Mem::FromRaw(const Variable* var)
{
  return Mem(var);
}

Mem Mem::FromBool(bool val)
{
  return Mem(new VariablePrimitiveBool(val));
}

Mem Mem::FromChar(char val)
{
  return Mem(new VariablePrimitiveChar(val));
}

Mem Mem::FromDouble(double val)
{
  return Mem(new VariablePrimitiveDouble(val));
}

Mem Mem::FromFloat(float val)
{
  return Mem(new VariablePrimitiveFloat(val));
}

Mem Mem::FromInt(int val)
{
  return Mem(new VariablePrimitiveInt(val));
}

Mem Mem::FromLong(long long val)
{
  return Mem(new VariablePrimitiveLong(val));
}

Mem Mem::FromString(std::string val)
{
  auto input = new char[val.size() + 1]();
  std::strcpy(input, val.c_str());
  return Mem(new VariablePrimitiveString(input));
}

Mem Mem::FromArray(std::vector<Mem> val)
{
  return Mem(new VariableArray(val));
}

Mem Mem::FromTuple(std::map<std::string, Mem> val)
{
  return Mem(new VariableTuple(val));
}

Mem Mem::FromPipeable(std::function<Mem(const Mem&)> val, bool no_args)
{
  return Mem(new VariablePipeable(
    [val](const Variable* args) {
      return val(Mem(args)).var;
    },
    no_args
  ));
}

Mem Mem::From(const val& value)
{
  auto type_name = value["type"].as<char>();
  auto data = value["data"];
  switch (type_name) {
  case VariableArray::TypeName:
    return Mem(new VariableArray(data));
  case VariablePipeable::TypeName:
    return Mem(new VariablePipeable(data));
  case VariablePrimitiveBool::TypeName:
    return Mem(new VariablePrimitiveBool(data));
  case VariablePrimitiveChar::TypeName:
    return Mem(new VariablePrimitiveChar(data));
  case VariablePrimitiveDouble::TypeName:
    return Mem(new VariablePrimitiveDouble(data));
  case VariablePrimitiveFloat::TypeName:
    return Mem(new VariablePrimitiveFloat(data));
  case VariablePrimitiveInt::TypeName:
    return Mem(new VariablePrimitiveInt(data));
  case VariablePrimitiveLong::TypeName:
    return Mem(new VariablePrimitiveLong(data));
  case VariablePrimitiveNull::TypeName:
    return Mem(new VariablePrimitiveNull(data));
  case VariablePrimitiveString::TypeName:
    return Mem(new VariablePrimitiveString(data));
  case VariableTuple::TypeName:
    return Mem(new VariableTuple(data));
  default:
    throw CinderblockException("Unknown data type");
  }
}
Mem Mem::Null()
{
  return Mem(new VariablePrimitiveNull());
}

Mem Mem::Empty()
{
  return Mem(nullptr);
}

void Mem::Cleanup()
{
  for (const auto& item : mem) {
    if (item.second == 0U) {
      delete item.first;
      mem[item.first] = -1U;
    }
  }
}

Mem::Mem()
{
  this->var = nullptr;
  this->initialise();
}

Mem::Mem(const Mem& sub)
{
  this->var = sub.var;
  this->initialise();
}

Mem::~Mem()
{
  if (this->var == nullptr) {
    return;
  }

  for (const auto& item : mem) {
    if (item.first == this->var) {
      mem[this->var] = item.second - 1U;
    }
  }
}

val Mem::raw() const
{
  return this->var->raw();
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

const Variable* Mem::get_var() const
{
  return this->var;
}

Mem Mem::operate_access(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_access(right.var));
}

Mem Mem::operate_add(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_add(right.var));
}

Mem Mem::operate_and(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_and(right.var));
}

Mem Mem::operate_divide(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_divide(right.var));
}

Mem Mem::operate_equals(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_equals(right.var));
}

Mem Mem::operate_greater_than(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_greater_than(right.var));
}

Mem Mem::operate_greater_than_or_equal_to(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_greater_than_or_equal_to(right.var));
}

Mem Mem::operate_in(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_in(right.var));
}

Mem Mem::operate_less_than(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_less_than(right.var));
}

Mem Mem::operate_less_than_or_equal_to(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_less_than_or_equal_to(right.var));
}

Mem Mem::operate_multiply(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_multiply(right.var));
}

Mem Mem::operate_not_equals(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_not_equals(right.var));
}

Mem Mem::operate_or(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_or(right.var));
}

Mem Mem::operate_invoke(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_invoke(right.get_var()));
}

Mem Mem::operate_pipe(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_pipe(right.var));
}

Mem Mem::operate_partial_pipe(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_partial_pipe(right.var));
}

Mem Mem::operate_subtract(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_subtract(right.var));
}

Mem Mem::operate_modulo(const Mem& right) const
{
  return Mem::FromRaw(this->var->operate_modulo(right.var));
}

void Mem::initialise()
{
  if (this->var == nullptr) {
    return;
  }

  for (const auto& item : mem) {
    if (item.first == this->var && item.second > 0U) {
      mem[this->var] = item.second + 1U;
      return;
    }
  }

  mem[this->var] = 1U;
}

Mem::Mem(const Variable* var)
{
  this->var = var;
  this->initialise();
}
}
