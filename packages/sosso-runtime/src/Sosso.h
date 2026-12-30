#pragma once

#include "Binary/App.h"
#include "Binary/Binary.h"
#include "Metadata/App.h"
#include "Storage/Frame.h"
#include "Storage/Mem.h"

class Sosso {
  public:
  Sosso(Binary::Binary* buf);
  ~Sosso();
  Mem run(std::string name, Mem args) const;
  Mem run(const Metadata::Func* meta_func, Mem args) const;
  std::vector<const Metadata::Func*> find_funcs_with_tag(std::string tag_name) const;
  std::vector<const Metadata::Func*> find_funcs_with_tag_of(std::string tag_name, std::string tag_value) const;

  private:
  Metadata::App* metadata;
  Binary::App* app;
};
