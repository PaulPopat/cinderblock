#include "Index.h"
#include "../Storage/Variable.h"
#include "../Storage/VariableArray.h"
#include "../Storage/VariablePrimitiveNull.h"

using namespace Storage;

namespace Binary {
Index::Index(Binary& binary)
  : index(Instruction::Parse(binary))
  , subject(Instruction::Parse(binary))
{
}

Variable Index::resolve(const Closure& closure) const
{
  auto subject = VariableArray::FromVariable(this->subject.resolve(closure));
  if (subject == nullptr) {
    return VariablePrimitiveNull();
  }

  auto index = this->index.resolve(closure).get_int();
  auto subject_values = subject->get_values();
  if (index >= subject_values.size()) {
    return VariablePrimitiveNull();
  }

  return subject_values[index];
}
}
