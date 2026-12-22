#pragma once

#include "../Storage/Closure.h"
#include "../Storage/Variable.h"
#include <functional>

using namespace Storage;

namespace Binary {
class Instruction {
  public:
  static Instruction Parse(const char* binary, int offset);
  static void Register(char identifier, std::function<Instruction(const char* binary, int offset)> init);
  virtual ~Instruction() { }

  virtual int get_end() const;

  virtual Variable resolve(const Closure& closure) const;
};
}
