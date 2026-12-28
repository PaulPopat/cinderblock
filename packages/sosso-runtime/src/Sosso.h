#pragma once

#include "Binary/App.h"
#include "Binary/Binary.h"
#include "Storage/Frame.h"
#include "Storage/Mem.h"

class Sosso {
  public:
  Sosso(Binary::Binary* buf);
  ~Sosso();
  Mem Run(std::string name, Mem args) const;

  private:
  Binary::App* app;
};
