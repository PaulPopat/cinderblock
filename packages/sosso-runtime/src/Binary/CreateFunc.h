#pragma once

#include "Storage/Closure.h"
#include "Binary.h"
#include "Instruction.h"
#include <vector>

using namespace Storage;

namespace Binary {
class CreateFunc {
  public:
  CreateFunc(Binary* binary);
  ~CreateFunc();

  std::string get_name() const;
  bool get_no_args() const;
  Mem exec(const Closure& closure, const Mem& args) const;

  private:
  char* name;
  bool no_args;
  std::vector<const Instruction*> sides;
  std::vector<const CreateFunc*> vars;
  const Instruction* returns;
};
}
