#include "ShapeLiteralString.h"
#include "init.h"

namespace Binary {

ShapeLiteralString::ShapeLiteralString(Binary* binary)
{
  this->value = binary->read_c_string();
}

ShapeLiteralString::~ShapeLiteralString()
{
  delete this->value;
}

const bool ShapeLiteralString::matches(const Mem& subject) const
{
  if (!subject.is_string()) {
    return false;
  }

  auto val = subject.get_string();

  return val.compare(this->value) == 0;
}
}
