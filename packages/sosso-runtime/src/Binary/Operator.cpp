#include "Operator.h"
#include "../CinderblockException.h"
#include "../Storage/Variable.h"

namespace Binary {
Operator::Operator(const char* binary, int offset)
  : type((OperatorType)binary[offset])
  , left(Instruction::Parse(binary, offset + 1))
  , right(Instruction::Parse(binary, this->left.get_end()))
  , end(this->right.get_end())
{
}

int Operator::get_end() const
{
  return this->end;
}

Variable Operator::resolve(const Closure& closure) const
{
  switch (this->type) {
  case OperatorType::Add: {
    return this->left.resolve(closure).operate_add(this->right.resolve(closure));
  }
  case OperatorType::And: {
    return this->left.resolve(closure).operate_and(this->right.resolve(closure));
  }
  case OperatorType::Divide: {
    return this->left.resolve(closure).operate_divide(this->right.resolve(closure));
  }
  case OperatorType::Equals: {
    return this->left.resolve(closure).operate_equals(this->right.resolve(closure));
  }
  case OperatorType::GreaterThan: {
    return this->left.resolve(closure).operate_greater_than(this->right.resolve(closure));
  }
  case OperatorType::GreaterThanOrEqualTo: {
    return this->left.resolve(closure).operate_greater_than_or_equal_to(this->right.resolve(closure));
  }
  case OperatorType::In: {
    return this->left.resolve(closure).operate_in(this->right.resolve(closure));
  }
  case OperatorType::LessThan: {
    return this->left.resolve(closure).operate_less_than(this->right.resolve(closure));
  }
  case OperatorType::LessThanOrEqualTo: {
    return this->left.resolve(closure).operate_less_than_or_equal_to(this->right.resolve(closure));
  }
  case OperatorType::Multiply: {
    return this->left.resolve(closure).operate_multiply(this->right.resolve(closure));
  }
  case OperatorType::NotEquals: {
    return this->left.resolve(closure).operate_not_equals(this->right.resolve(closure));
  }
  case OperatorType::Or: {
    return this->left.resolve(closure).operate_or(this->right.resolve(closure));
  }
  case OperatorType::Pipe: {
    return this->left.resolve(closure).operate_pipe(this->right.resolve(closure));
  }
  case OperatorType::PartialPipe: {
    return this->left.resolve(closure).operate_partial_pipe(this->right.resolve(closure));
  }
  case OperatorType::Subtract: {
    return this->left.resolve(closure).operate_subtract(this->right.resolve(closure));
  }
  case OperatorType::Modulo: {
    return this->left.resolve(closure).operate_modulo(this->right.resolve(closure));
  }
  default: {
    throw CinderblockException("Unknown operation");
  }
  }
}
}
