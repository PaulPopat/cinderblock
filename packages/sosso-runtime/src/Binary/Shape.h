#pragma once

#include "Storage/Mem.h"

using namespace Storage;

namespace Binary {
class Shape {
  public:
  virtual ~Shape() { }

  virtual const bool matches(const Mem& subject) const;
};
}
