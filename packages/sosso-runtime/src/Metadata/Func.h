#pragma once

#include "Binary/Binary.h"
#include "Tag.h"

namespace Metadata {
class Func {
  public:
  Func(Binary::Binary* binary);
  ~Func();

  std::string get_name() const;
  std::string get_id() const;
  std::vector<const Tag*> get_tags() const;

  bool has_tag(std::string tag_name) const;
  bool has_tag_of(std::string tag_name, std::string tag_value) const;

  private:
  char* name;
  char* id;
  std::vector<const Tag*> tags;
};
}
