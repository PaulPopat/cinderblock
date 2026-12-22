#pragma once

#include "../Storage/Closure.h"
#include "../Storage/Variable.h"
#include "../Storage/VariableTuple.h"
#include "Binary.h"
#include "Instruction.h"
#include <vector>

using namespace Storage;

namespace Binary {
class CreateFunc {
  public:
  CreateFunc(Binary& binary);
  ~CreateFunc();

  std::string get_name() const;
  bool get_no_args() const;
  Variable exec(const Closure& closure, const VariableTuple& args) const;

  private:
  char* name;
  bool no_args;
  std::vector<CreateFunc> vars;
  Instruction returns;
};
}
