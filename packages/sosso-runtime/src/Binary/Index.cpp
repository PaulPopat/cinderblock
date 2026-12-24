#include "Index.h"
#include "init.h"

using namespace Storage;

namespace Binary {
Index::Index(Binary* binary)
{
  this->index = GetInstruction(binary);
  this->subject = GetInstruction(binary);
}

Index::~Index()
{
  delete this->index;
  delete this->subject;
}

Mem Index::resolve(const Closure& closure) const
{
  auto subject = this->subject->resolve(closure);
  if (subject.is_null()) {
    return subject;
  }

  auto index = this->index->resolve(closure).get_int();
  auto subject_values = subject.get_array();
  if (index >= subject_values.size()) {
    return Mem::Null();
  }

  return subject_values[index];
}
}
