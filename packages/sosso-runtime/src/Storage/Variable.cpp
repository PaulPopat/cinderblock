#include "Variable.h"
#include "CinderblockException.h"

namespace Storage {
val Variable::raw() const
{
  return val::null();
}

bool Variable::is_null() const
{
  return false;
}

bool Variable::is_string() const
{
  return false;
}

bool Variable::is_tuple() const
{
  return false;
}

bool Variable::is_array() const
{
  return false;
}

bool Variable::is_pipeable() const
{
  return false;
}

bool Variable::is_bool() const
{
  return false;
}

bool Variable::is_char() const
{
  return false;
}

bool Variable::is_double() const
{
  return false;
}

bool Variable::is_float() const
{
  return false;
}

bool Variable::is_int() const
{
  return false;
}

bool Variable::is_long() const
{
  return false;
}

bool Variable::get_bool() const
{
  throw CinderblockException("Could not get bool");
}

char Variable::get_char() const
{
  throw CinderblockException("Could not get char");
}

int Variable::get_int() const
{
  throw CinderblockException("Could not get int");
}

long long Variable::get_long() const
{
  throw CinderblockException("Could not get long");
}

float Variable::get_float() const
{
  throw CinderblockException("Could not get float");
}

double Variable::get_double() const
{
  throw CinderblockException("Could not get double");
}

std::string Variable::get_string() const
{
  throw CinderblockException("Could not get string");
}

std::vector<const Variable*> Variable::get_array() const
{
  auto result = std::vector<const Variable*>();

  result.push_back(this);
  return result;
}

std::map<std::string, const Variable*> Variable::get_struct() const
{
  throw CinderblockException("Not a struct");
}

bool Variable::get_no_args() const
{
  throw CinderblockException("Not a pipeable");
}

const Variable* Variable::operate_access(const Variable* right) const
{
  throw CinderblockException("Not a struct");
}

const Variable* Variable::operate_add(const Variable* right) const
{
  throw CinderblockException("Invalid maths from");
}

const Variable* Variable::operate_and(const Variable* right) const
{
  throw CinderblockException("Invalid maths");
}

const Variable* Variable::operate_divide(const Variable* right) const
{
  throw CinderblockException("Invalid maths");
}

const Variable* Variable::operate_equals(const Variable* right) const
{
  throw CinderblockException("Invalid maths");
}

const Variable* Variable::operate_greater_than(const Variable* right) const
{
  throw CinderblockException("Invalid maths");
}

const Variable* Variable::operate_greater_than_or_equal_to(const Variable* right) const
{
  throw CinderblockException("Invalid maths");
}

const Variable* Variable::operate_in(const Variable* right) const
{
  throw CinderblockException("Invalid maths");
}

const Variable* Variable::operate_less_than(const Variable* right) const
{
  throw CinderblockException("Invalid maths");
}

const Variable* Variable::operate_less_than_or_equal_to(const Variable* right) const
{
  throw CinderblockException("Invalid maths");
}

const Variable* Variable::operate_multiply(const Variable* right) const
{
  throw CinderblockException("Invalid maths");
}

const Variable* Variable::operate_not_equals(const Variable* right) const
{
  throw CinderblockException("Invalid maths");
}

const Variable* Variable::operate_or(const Variable* right) const
{
  throw CinderblockException("Invalid maths");
}

const Variable* Variable::operate_invoke(const Variable* left) const
{
  throw CinderblockException("Invalid maths");
}

const Variable* Variable::operate_pipe(const Variable* right) const
{
  throw CinderblockException("Invalid maths");
}

const Variable* Variable::operate_partial_pipe(const Variable* right) const
{
  throw CinderblockException("Invalid maths");
}

const Variable* Variable::operate_subtract(const Variable* right) const
{
  throw CinderblockException("Invalid maths");
}

const Variable* Variable::operate_modulo(const Variable* right) const
{
  throw CinderblockException("Invalid maths");
}
}
