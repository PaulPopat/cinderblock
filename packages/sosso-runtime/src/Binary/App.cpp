#include "App.h"
#include "../CinderblockException.h"
#include "../Storage/VariablePipeable.h"
#include "Access.h"
#include "Arg.h"
#include "ArrayAdd.h"
#include "Binary.h"
#include "CreateFunc.h"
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
#include "Shape.h"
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
#include <string>

namespace Binary {
App::App(Binary& binary)
{
  Instruction::Register(Access::TypeName, [](Binary& binary) {
    return Access(binary);
  });
  Instruction::Register(Arg::TypeName, [](Binary& binary) {
    return Arg(binary);
  });
  Instruction::Register(ArrayAdd::TypeName, [](Binary& binary) {
    return ArrayAdd(binary);
  });
  Instruction::Register(External::TypeName, [](Binary& binary) {
    return External(binary);
  });
  Instruction::Register(LiteralArray::TypeName, [](Binary& binary) {
    return LiteralArray(binary);
  });
  Instruction::Register(LiteralBool::TypeName, [](Binary& binary) {
    return LiteralBool(binary);
  });
  Instruction::Register(LiteralChar::TypeName, [](Binary& binary) {
    return LiteralChar(binary);
  });
  Instruction::Register(LiteralDouble::TypeName, [](Binary& binary) {
    return LiteralDouble(binary);
  });
  Instruction::Register(LiteralFloat::TypeName, [](Binary& binary) {
    return LiteralFloat(binary);
  });
  Instruction::Register(LiteralInt::TypeName, [](Binary& binary) {
    return LiteralInt(binary);
  });
  Instruction::Register(LiteralLong::TypeName, [](Binary& binary) {
    return LiteralLong(binary);
  });
  Instruction::Register(LiteralNull::TypeName, [](Binary& binary) {
    return LiteralNull(binary);
  });
  Instruction::Register(LiteralString::TypeName, [](Binary& binary) {
    return LiteralString(binary);
  });
  Instruction::Register(Not::TypeName, [](Binary& binary) {
    return Not(binary);
  });
  Instruction::Register(Operator::TypeName, [](Binary& binary) {
    return Operator(binary);
  });
  Instruction::Register(Reference::TypeName, [](Binary& binary) {
    return Reference(binary);
  });
  Instruction::Register(Ternary::TypeName, [](Binary& binary) {
    return Ternary(binary);
  });
  Instruction::Register(Tuple::TypeName, [](Binary& binary) {
    return Tuple(binary);
  });
  Instruction::Register(Is::TypeName, [](Binary& binary) {
    return Is(binary);
  });
  Instruction::Register(Index::TypeName, [](Binary& binary) {
    return Index(binary);
  });

  Shape::Register(ShapeArray::TypeName, [](Binary& binary) {
    return ShapeArray(binary);
  });
  Shape::Register(ShapeBool::TypeName, [](Binary& binary) {
    return ShapeBool(binary);
  });
  Shape::Register(ShapeChar::TypeName, [](Binary& binary) {
    return ShapeChar(binary);
  });
  Shape::Register(ShapeDouble::TypeName, [](Binary& binary) {
    return ShapeDouble(binary);
  });
  Shape::Register(ShapeFloat::TypeName, [](Binary& binary) {
    return ShapeFloat(binary);
  });
  Shape::Register(ShapeInt::TypeName, [](Binary& binary) {
    return ShapeInt(binary);
  });
  Shape::Register(ShapeLong::TypeName, [](Binary& binary) {
    return ShapeLong(binary);
  });
  Shape::Register(ShapeNull::TypeName, [](Binary& binary) {
    return ShapeNull(binary);
  });
  Shape::Register(ShapePipeable::TypeName, [](Binary& binary) {
    return ShapePipeable(binary);
  });
  Shape::Register(ShapeString::TypeName, [](Binary& binary) {
    return ShapeString(binary);
  });
  Shape::Register(ShapeTuple::TypeName, [](Binary& binary) {
    return ShapeTuple(binary);
  });
  Shape::Register(ShapeUnknown::TypeName, [](Binary& binary) {
    return ShapeUnknown(binary);
  });
  Shape::Register(ShapeUnion::TypeName, [](Binary& binary) {
    return ShapeUnion(binary);
  });

  auto functions = binary.read_array<CreateFunc>([](Binary& binary) {
    return CreateFunc(binary);
  });

  this->functions = functions;
}

std::vector<CreateFunc> App::get_functions() const
{
  return this->functions;
}

const CreateFunc& App::find(std::string name) const
{
  for (const auto& func : this->functions) {
    if (func.get_name().compare(name) == 0) {
      return func;
    }
  }

  throw CinderblockException("Func not found");
}
}
