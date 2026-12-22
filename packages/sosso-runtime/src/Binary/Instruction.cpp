#include "Instruction.h"
#include "../CinderblockException.h"
#include "../Storage/VariablePrimitiveNull.h"
#include <vector>

namespace Binary {
struct ParserInfo {
  char identifier;
  std::function<Instruction(Binary&)> init;
};

auto parsers = std::vector<ParserInfo>();

Instruction Instruction::Parse(Binary& binary)
{
  auto identifier = *binary.read<char>();
  for (const auto& parser : parsers) {
    if (parser.identifier == identifier) {
      return parser.init(binary);
    }
  }

  throw CinderblockException("Invalid instruction. Check compiler version vs runner version.");
}

void Instruction::Register(char identifier, std::function<Instruction(Binary& binary)> init)
{
  auto info = ParserInfo();
  info.identifier = identifier;
  info.init = init;
  parsers.push_back(info);
}

Variable Instruction::resolve(const Closure& closure) const
{
  return VariablePrimitiveNull();
}
}
