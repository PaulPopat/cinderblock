#pragma once

#include "Binary/Binary.h"

namespace Metadata {
class Tag {
  public:
  Tag(Binary::Binary* binary);
  ~Tag();

  std::string get_key() const;
  std::string get_value() const;

  private:
  char* key;
  char* value;
};
}
