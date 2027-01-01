#include "string.h"

Mem Globals::string_fromCharArray(const Mem& props)
{
  auto items = props.get_struct()["_s"].get_array();
  std::string result = "";

  for (const auto &item : items) {
    result += item.get_char();
  }

  return Mem::FromString(result);
}
