#include "App.h"
#include "../CinderblockException.h"
#include "../Storage/VariablePipeable.h"
#include "Access.h"
#include "Arg.h"
#include "ArrayAdd.h"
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
#include "extract.h"
#include <string>

namespace Binary {
App::App(const char* binary)
{
  Instruction::Register(Access::TypeName, [](const char* binary, int offset) {
    return Access(binary, offset);
  });
  Instruction::Register(Arg::TypeName, [](const char* binary, int offset) {
    return Arg(binary, offset);
  });
  Instruction::Register(ArrayAdd::TypeName, [](const char* binary, int offset) {
    return ArrayAdd(binary, offset);
  });
  Instruction::Register(External::TypeName, [](const char* binary, int offset) {
    return External(binary, offset);
  });
  Instruction::Register(LiteralArray::TypeName, [](const char* binary, int offset) {
    return LiteralArray(binary, offset);
  });
  Instruction::Register(LiteralBool::TypeName, [](const char* binary, int offset) {
    return LiteralBool(binary, offset);
  });
  Instruction::Register(LiteralChar::TypeName, [](const char* binary, int offset) {
    return LiteralChar(binary, offset);
  });
  Instruction::Register(LiteralDouble::TypeName, [](const char* binary, int offset) {
    return LiteralDouble(binary, offset);
  });
  Instruction::Register(LiteralFloat::TypeName, [](const char* binary, int offset) {
    return LiteralFloat(binary, offset);
  });
  Instruction::Register(LiteralInt::TypeName, [](const char* binary, int offset) {
    return LiteralInt(binary, offset);
  });
  Instruction::Register(LiteralLong::TypeName, [](const char* binary, int offset) {
    return LiteralLong(binary, offset);
  });
  Instruction::Register(LiteralNull::TypeName, [](const char* binary, int offset) {
    return LiteralNull(binary, offset);
  });
  Instruction::Register(LiteralString::TypeName, [](const char* binary, int offset) {
    return LiteralString(binary, offset);
  });
  Instruction::Register(Not::TypeName, [](const char* binary, int offset) {
    return Not(binary, offset);
  });
  Instruction::Register(Operator::TypeName, [](const char* binary, int offset) {
    return Operator(binary, offset);
  });
  Instruction::Register(Reference::TypeName, [](const char* binary, int offset) {
    return Reference(binary, offset);
  });
  Instruction::Register(Ternary::TypeName, [](const char* binary, int offset) {
    return Ternary(binary, offset);
  });
  Instruction::Register(Tuple::TypeName, [](const char* binary, int offset) {
    return Tuple(binary, offset);
  });
  Instruction::Register(Is::TypeName, [](const char* binary, int offset) {
    return Is(binary, offset);
  });
  Instruction::Register(Index::TypeName, [](const char* binary, int offset) {
    return Index(binary, offset);
  });

  Shape::Register(ShapeArray::TypeName, [](const char* binary, int offset) {
    return ShapeArray(binary, offset);
  });
  Shape::Register(ShapeBool::TypeName, [](const char* binary, int offset) {
    return ShapeBool(binary, offset);
  });
  Shape::Register(ShapeChar::TypeName, [](const char* binary, int offset) {
    return ShapeChar(binary, offset);
  });
  Shape::Register(ShapeDouble::TypeName, [](const char* binary, int offset) {
    return ShapeDouble(binary, offset);
  });
  Shape::Register(ShapeFloat::TypeName, [](const char* binary, int offset) {
    return ShapeFloat(binary, offset);
  });
  Shape::Register(ShapeInt::TypeName, [](const char* binary, int offset) {
    return ShapeInt(binary, offset);
  });
  Shape::Register(ShapeLong::TypeName, [](const char* binary, int offset) {
    return ShapeLong(binary, offset);
  });
  Shape::Register(ShapeNull::TypeName, [](const char* binary, int offset) {
    return ShapeNull(binary, offset);
  });
  Shape::Register(ShapePipeable::TypeName, [](const char* binary, int offset) {
    return ShapePipeable(binary, offset);
  });
  Shape::Register(ShapeString::TypeName, [](const char* binary, int offset) {
    return ShapeString(binary, offset);
  });
  Shape::Register(ShapeTuple::TypeName, [](const char* binary, int offset) {
    return ShapeTuple(binary, offset);
  });
  Shape::Register(ShapeUnknown::TypeName, [](const char* binary, int offset) {
    return ShapeUnknown(binary, offset);
  });
  Shape::Register(ShapeUnion::TypeName, [](const char* binary, int offset) {
    return ShapeUnion(binary, offset);
  });

  auto functions = extract_array<CreateFunc>(binary, 0, [](const char* binary, int offset) {
    auto final = CreateFunc(binary, offset);
    ExtractArrayItemResult<CreateFunc> result = {
      final,
      final.get_end()
    };

    return result;
  });

  this->functions = functions.data;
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
