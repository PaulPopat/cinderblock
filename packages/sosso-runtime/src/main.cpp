#include "Binary/App.h"
#include "Binary/Binary.h"
#include "CinderblockException.h"
#include "Sosso.h"
#include "Storage/Closure.h"
#include "Storage/Frame.h"
#include <emscripten/bind.h>
#include <emscripten/val.h>
#include <vector>

using namespace emscripten;

Binary::App* app;
Storage::Frame globals;

val LoadApp(std::string buf, CinderBlockFrame globals)
{
  try {
    auto result = std::unique_ptr<Sosso>(new Sosso(buf, globals));
    return val(std::move(result));
  } catch (CinderblockException err) {
    auto result = val::object();
    result.set("is_success", false);
    result.set("error", err.what());

    return result;
  }
}

EMSCRIPTEN_BINDINGS(my_module)
{
  function("LoadApp", &LoadApp);
}
