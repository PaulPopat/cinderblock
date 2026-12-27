#include "init.h"
#include "Access.h"
#include "Arg.h"
#include "ArrayAdd.h"
#include "CinderblockException.h"
#include "External.h"
#include "Index.h"
#include "Is.h"
#include "LiteralArray.h"
#include "LiteralBool.h"
#include "LiteralChar.h"
#include "LiteralDouble.h"
#include "LiteralFloat.h"
#include "LiteralInt.h"
#include "LiteralLong.h"
#include "LiteralNull.h"
#include "LiteralString.h"
#include "Not.h"
#include "Operator.h"
#include "Reference.h"
#include "ShapeArray.h"
#include "ShapeBool.h"
#include "ShapeChar.h"
#include "ShapeDouble.h"
#include "ShapeFloat.h"
#include "ShapeInt.h"
#include "ShapeLiteralString.h"
#include "ShapeLong.h"
#include "ShapeNull.h"
#include "ShapePipeable.h"
#include "ShapeString.h"
#include "ShapeTuple.h"
#include "ShapeUnion.h"
#include "ShapeUnknown.h"
#include "Ternary.h"
#include "Tuple.h"

namespace Binary {
const Instruction* GetInstruction(Binary* binary)
{
  auto identifier = *binary->read<char>();
  switch (identifier) {
  case Access::TypeName:
    return new Access(binary);
  case Arg::TypeName:
    return new Arg(binary);
  case ArrayAdd::TypeName:
    return new ArrayAdd(binary);
  case External::TypeName:
    return new External(binary);
  case Index::TypeName:
    return new Index(binary);
  case Is::TypeName:
    return new Is(binary);
  case LiteralArray::TypeName:
    return new LiteralArray(binary);
  case LiteralBool::TypeName:
    return new LiteralBool(binary);
  case LiteralChar::TypeName:
    return new LiteralChar(binary);
  case LiteralDouble::TypeName:
    return new LiteralDouble(binary);
  case LiteralFloat::TypeName:
    return new LiteralFloat(binary);
  case LiteralInt::TypeName:
    return new LiteralInt(binary);
  case LiteralLong::TypeName:
    return new LiteralLong(binary);
  case LiteralNull::TypeName:
    return new LiteralNull(binary);
  case LiteralString::TypeName:
    return new LiteralString(binary);
  case Not::TypeName:
    return new Not(binary);
  case Operator::TypeName:
    return new Operator(binary);
  case Reference::TypeName:
    return new Reference(binary);
  case Ternary::TypeName:
    return new Ternary(binary);
  case Tuple::TypeName:
    return new Tuple(binary);
  default:
    throw CinderblockException("Invalid instruction. Check compiler version vs runner version.");
  }
}

const Shape* GetShape(Binary* binary)
{
  auto identifier = *binary->read<char>();
  switch (identifier) {
  case ShapeArray::TypeName:
    return new ShapeArray(binary);
  case ShapeBool::TypeName:
    return new ShapeBool(binary);
  case ShapeChar::TypeName:
    return new ShapeChar(binary);
  case ShapeDouble::TypeName:
    return new ShapeDouble(binary);
  case ShapeFloat::TypeName:
    return new ShapeFloat(binary);
  case ShapeInt::TypeName:
    return new ShapeInt(binary);
  case ShapeLong::TypeName:
    return new ShapeLong(binary);
  case ShapeNull::TypeName:
    return new ShapeNull(binary);
  case ShapePipeable::TypeName:
    return new ShapePipeable(binary);
  case ShapeString::TypeName:
    return new ShapeString(binary);
  case ShapeTuple::TypeName:
    return new ShapeTuple(binary);
  case ShapeUnion::TypeName:
    return new ShapeUnion(binary);
  case ShapeUnknown::TypeName:
    return new ShapeUnknown(binary);
  case ShapeLiteralString::TypeName:
    return new ShapeLiteralString(binary);
  default:
    throw CinderblockException("Invalid shape. Check compiler version vs runner version.");
  }
}
}
