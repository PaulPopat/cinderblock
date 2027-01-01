#include "array.h"

Mem Globals::array_length(const Mem& props)
{
  auto _s = props.get_struct()["_s"];
  if (!_s.is_array()) {
    return Mem::Null();
  }

  return Mem::FromInt(_s.get_array().size());
}
