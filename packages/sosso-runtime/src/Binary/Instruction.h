#pragma once

#include "Storage/Closure.h"
#include "Storage/Mem.h"

using namespace Storage;

namespace Binary {
class Instruction {
  public:
  virtual ~Instruction() { }

  virtual Mem resolve(const Closure& closure) const;
};
}
