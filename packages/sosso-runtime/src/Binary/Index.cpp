#include "Index.h"
#include "../Storage/Variable.h"
#include "../Storage/VariableArray.h"
#include "../Storage/VariablePrimitiveNull.h"

#include "extract.h"

using namespace Storage;

namespace Binary {
Index::Index(const char* binary, int offset)
  : index(Instruction::Parse(binary, offset))
  , subject(Instruction::Parse(binary, this->index.get_end()))
  , end(this->subject.get_end())
{
}

int Index::get_end() const
{
  return this->end;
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
