#include "Binary/App.h"
#include "Binary/Binary.h"
#include "CinderblockException.h"
#include "Storage/Closure.h"
#include "Storage/Frame.h"
#include <emscripten/bind.h>
#include <emscripten/val.h>
#include <vector>

using namespace emscripten;

EMSCRIPTEN_DECLARE_VAL_TYPE(ActionReport);
EMSCRIPTEN_DECLARE_VAL_TYPE(CinderBlockVal);
EMSCRIPTEN_DECLARE_VAL_TYPE(CinderBlockCallbackVal);
EMSCRIPTEN_DECLARE_VAL_TYPE(CinderBlockFrame);
EMSCRIPTEN_DECLARE_VAL_TYPE(CinderBlockTuple);

Binary::App* app;
Storage::Frame globals;

ActionReport LoadApp(std::string buf)
{
  try {
    auto data = new Binary::Binary(buf.data());
    app = new Binary::App(data);

    auto result = val::object();
    result.set("is_success", true);

    return (ActionReport)result;
  } catch (CinderblockException err) {
    auto result = val::object();
    result.set("is_success", false);
    result.set("error", err.what());

    return (ActionReport)result;
  }
}

ActionReport LoadGlobals(CinderBlockFrame subject)
{
  try {
    globals = Storage::Frame::From(subject);

    auto result = val::object();
    result.set("is_success", true);

    return (ActionReport)result;
  } catch (CinderblockException err) {
    auto result = val::object();
    result.set("is_success", false);
    result.set("error", err.what());

    return (ActionReport)result;
  }
}

CinderBlockVal Run(std::string name, CinderBlockTuple args)
{
  auto parent = Storage::Closure(&globals, std::vector<const Storage::Frame*>());

  try {
    auto func = app->find(name);
    auto frame = Frame();
    auto closure = parent.with_frame(&frame);

    for (const auto& func : app->get_functions()) {
      frame.add_variable(
        func->get_name(),
        Mem::FromPipeable(
          [closure, func](const Mem& inner_args) {
            return func->exec(closure, inner_args);
          },
          func->get_no_args()
        )
      );
    }

    auto var = func->exec(closure, Mem::From(args));

    auto value = var.raw();

    auto result = val::object();
    result.set("is_success", true);
    result.set("data", value);

    return (CinderBlockVal)result;
  } catch (CinderblockException err) {
    auto result = val::object();
    result.set("is_success", false);
    result.set("error", err.what());

    return (CinderBlockVal)result;
  }
}

CinderBlockCallbackVal Callback(long long memaddress, CinderBlockTuple args)
{
  try {
    auto func = (std::function<Mem(const Mem&)>*)memaddress;
    auto var = (*func)(Mem::From(args));

    auto value = var.raw();

    auto result = val::object();
    result.set("is_success", true);
    result.set("data", value);

    return (CinderBlockCallbackVal)result;
  } catch (CinderblockException err) {
    auto result = val::object();
    result.set("is_success", false);
    result.set("error", err.what());

    return (CinderBlockCallbackVal)result;
  }
}

EMSCRIPTEN_BINDINGS(my_module)
{
  function("Run", &Run, async());
  function("Callback", &Callback, async());
  function("LoadGlobals", &LoadGlobals);
  function("LoadApp", &LoadApp);

  register_type<CinderBlockVal>("{ is_success: true, data: { type: number, data: any }} | { is_success: false, error: string }");
  register_type<CinderBlockCallbackVal>("{ is_success: true, data: { type: number, data: any } } | { is_success: false, error: string }");
  register_type<CinderBlockFrame>("Array<{ name: string, value: any }>");
  register_type<CinderBlockTuple>("{ type: 10, data: Array<any> }");
  register_type<ActionReport>("{ is_success: boolean, error?: string }");
}
