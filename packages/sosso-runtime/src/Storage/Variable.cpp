#include "Variable.h"
#include "CinderblockException.h"

namespace Storage {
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

std::string Variable::serialise() const
{
  return std::string();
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

std::vector<std::shared_ptr<const Variable>> Variable::get_array() const
{
  return std::vector<std::shared_ptr<const Variable>>();
}

std::map<std::string, std::shared_ptr<const Variable>> Variable::get_struct() const
{
  throw CinderblockException("Not a struct");
}

bool Variable::get_no_args() const
{
  throw CinderblockException("Not a pipeable");
}

std::shared_ptr<const Variable> Variable::operate_access(std::shared_ptr<const Variable> right) const
{
  throw CinderblockException("Not a struct");
}

std::shared_ptr<const Variable> Variable::operate_add(std::shared_ptr<const Variable> right) const
{
  throw CinderblockException("Invalid maths from");
}

std::shared_ptr<const Variable> Variable::operate_and(std::shared_ptr<const Variable> right) const
{
  throw CinderblockException("Invalid maths");
}

std::shared_ptr<const Variable> Variable::operate_divide(std::shared_ptr<const Variable> right) const
{
  throw CinderblockException("Invalid maths");
}

std::shared_ptr<const Variable> Variable::operate_equals(std::shared_ptr<const Variable> right) const
{
  throw CinderblockException("Invalid maths");
}

std::shared_ptr<const Variable> Variable::operate_greater_than(std::shared_ptr<const Variable> right) const
{
  throw CinderblockException("Invalid maths");
}

std::shared_ptr<const Variable> Variable::operate_greater_than_or_equal_to(std::shared_ptr<const Variable> right) const
{
  throw CinderblockException("Invalid maths");
}

std::shared_ptr<const Variable> Variable::operate_in(std::shared_ptr<const Variable> right) const
{
  throw CinderblockException("Invalid maths");
}

std::shared_ptr<const Variable> Variable::operate_less_than(std::shared_ptr<const Variable> right) const
{
  throw CinderblockException("Invalid maths");
}

std::shared_ptr<const Variable> Variable::operate_less_than_or_equal_to(std::shared_ptr<const Variable> right) const
{
  throw CinderblockException("Invalid maths");
}

std::shared_ptr<const Variable> Variable::operate_multiply(std::shared_ptr<const Variable> right) const
{
  throw CinderblockException("Invalid maths");
}

std::shared_ptr<const Variable> Variable::operate_not_equals(std::shared_ptr<const Variable> right) const
{
  throw CinderblockException("Invalid maths");
}

std::shared_ptr<const Variable> Variable::operate_or(std::shared_ptr<const Variable> right) const
{
  throw CinderblockException("Invalid maths");
}

std::shared_ptr<const Variable> Variable::operate_invoke(std::shared_ptr<const Variable> left) const
{
  throw CinderblockException("Invalid maths");
}

std::shared_ptr<const Variable> Variable::operate_pipe(std::shared_ptr<const Variable> right) const
{
  throw CinderblockException("Invalid maths");
}

std::shared_ptr<const Variable> Variable::operate_partial_pipe(std::shared_ptr<const Variable> right) const
{
  throw CinderblockException("Invalid maths");
}

std::shared_ptr<const Variable> Variable::operate_subtract(std::shared_ptr<const Variable> right) const
{
  throw CinderblockException("Invalid maths");
}

std::shared_ptr<const Variable> Variable::operate_modulo(std::shared_ptr<const Variable> right) const
{
  throw CinderblockException("Invalid maths");
}
}
