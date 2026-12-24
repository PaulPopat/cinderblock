#pragma once

#include "Binary/App.h"
#include "Storage/Frame.h"
#include <emscripten.h>
#include <emscripten/bind.h>
#include <emscripten/val.h>

using namespace emscripten;

EMSCRIPTEN_DECLARE_VAL_TYPE(ActionReport);
EMSCRIPTEN_DECLARE_VAL_TYPE(CinderBlockVal);
EMSCRIPTEN_DECLARE_VAL_TYPE(CinderBlockFrame);
EMSCRIPTEN_DECLARE_VAL_TYPE(CinderBlockTuple);

class Sosso {
  public:
  Sosso(std::string buf, CinderBlockFrame globals);
  ~Sosso();
  CinderBlockVal Run(std::string name, CinderBlockTuple args);

  private:
  Binary::App* app;
  Storage::Frame* globals;
};
