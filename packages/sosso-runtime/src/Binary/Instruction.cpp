#include "Instruction.h"
#include "../CinderblockException.h"
#include "../Storage/VariablePrimitiveNull.h"
#include <vector>

namespace Binary {
struct ParserInfo {
  char identifier;
  std::function<Instruction(const char* binary, int offset)> init;
};

auto parsers = std::vector<ParserInfo>();

Instruction Instruction::Parse(const char* binary, int offset)
{
  auto identifier = binary[offset];
  for (const auto& parser : parsers) {
    if (parser.identifier == identifier) {
      return parser.init(binary, offset + 1);
    }
  }

  throw CinderblockException("Invalid instruction. Check compiler version vs runner version.");
}

void Instruction::Register(char identifier, std::function<Instruction(const char* binary, int offset)> init)
{
  auto info = ParserInfo();
  info.identifier = identifier;
  info.init = init;
  parsers.push_back(info);
}

int Instruction::get_end() const
{
  return 0;
}

Variable Instruction::resolve(const Closure& closure) const
{
  return VariablePrimitiveNull();
}
}
