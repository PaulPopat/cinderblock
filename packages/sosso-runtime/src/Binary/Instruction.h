#pragma once

#include "../Storage/Closure.h"
#include "../Storage/Variable.h"
#include "Binary.h"
#include <functional>

using namespace Storage;

namespace Binary {
class Instruction {
  public:
  static Instruction Parse(Binary& binary);
  static void Register(char identifier, std::function<Instruction(Binary& binary)> init);
  virtual ~Instruction() { }

  virtual Variable resolve(const Closure& closure) const;
};
}
