#include "console.h"
#include <iostream>

Mem Globals::console_log(const Mem& props)
{
  std::cout << props.get_struct()["_s"].get_string() + "\n";
  return Mem::Null();
}
