#include "init.h"
#include "CinderblockException.h"
#include "Access.h"
#include "Arg.h"
#include "ArrayAdd.h"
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
Instruction GetInstruction(Binary& binary)
{
  auto identifier = *binary.read<char>();
  switch (identifier) {
  case Access::TypeName:
    return Access(binary);
  case Arg::TypeName:
    return Arg(binary);
  case ArrayAdd::TypeName:
    return ArrayAdd(binary);
  case External::TypeName:
    return External(binary);
  case Index::TypeName:
    return Index(binary);
  case Is::TypeName:
    return Is(binary);
  case LiteralArray::TypeName:
    return LiteralArray(binary);
  case LiteralBool::TypeName:
    return LiteralBool(binary);
  case LiteralChar::TypeName:
    return LiteralChar(binary);
  case LiteralDouble::TypeName:
    return LiteralDouble(binary);
  case LiteralFloat::TypeName:
    return LiteralFloat(binary);
  case LiteralInt::TypeName:
    return LiteralInt(binary);
  case LiteralLong::TypeName:
    return LiteralLong(binary);
  case LiteralNull::TypeName:
    return LiteralNull(binary);
  case LiteralString::TypeName:
    return LiteralString(binary);
  case Not::TypeName:
    return Not(binary);
  case Operator::TypeName:
    return Operator(binary);
  case Reference::TypeName:
    return Reference(binary);
  case Ternary::TypeName:
    return Ternary(binary);
  case Tuple::TypeName:
    return Tuple(binary);
  default:
    throw CinderblockException("Invalid instruction. Check compiler version vs runner version.");
  }
}

Shape GetShape(Binary& binary)
{
  auto identifier = *binary.read<char>();
  switch (identifier) {
  case ShapeArray::TypeName:
    return ShapeArray(binary);
  case ShapeBool::TypeName:
    return ShapeBool(binary);
  case ShapeChar::TypeName:
    return ShapeChar(binary);
  case ShapeDouble::TypeName:
    return ShapeDouble(binary);
  case ShapeFloat::TypeName:
    return ShapeFloat(binary);
  case ShapeInt::TypeName:
    return ShapeInt(binary);
  case ShapeLong::TypeName:
    return ShapeLong(binary);
  case ShapeNull::TypeName:
    return ShapeNull(binary);
  case ShapePipeable::TypeName:
    return ShapePipeable(binary);
  case ShapeString::TypeName:
    return ShapeString(binary);
  case ShapeTuple::TypeName:
    return ShapeTuple(binary);
  case ShapeUnion::TypeName:
    return ShapeUnion(binary);
  case ShapeUnknown::TypeName:
    return ShapeUnknown(binary);
  default:
    throw CinderblockException("Invalid shape. Check compiler version vs runner version.");
  }
}
}
