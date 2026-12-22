#include "Shape.h"
#include "../CinderblockException.h"
#include "Binary.h"

namespace Binary {
struct ShapeParserInfo {
  char identifier;
  std::function<Shape(Binary& binary)> init;
};

std::vector<ShapeParserInfo*> shape_parsers = std::vector<ShapeParserInfo*>();

Shape Shape::Parse(Binary& binary)
{
  auto identifier = *binary.read<char>();
  for (const auto& parser : shape_parsers) {
    if (parser->identifier == identifier) {
      return parser->init(binary);
    }
  }

  throw CinderblockException("Invalid shape. Check compiler version vs runner version.");
}

void Shape::Register(char identifier, std::function<Shape(Binary& binary)> init)
{
  auto info = new ShapeParserInfo();
  info->identifier = identifier;
  info->init = init;
  shape_parsers.push_back(info);
}

const int Shape::get_end() const
{
  return 0;
}

const bool Shape::matches(const Variable& subject) const
{
  return false;
}
}
