#include "Sosso.h"
#include "Binary/Binary.h"
#include "CinderblockException.h"

Sosso::Sosso(std::string buf, CinderBlockFrame globals)
{
  auto data = new Binary::Binary(buf.data());
  this->app = new Binary::App(data);
  delete data;

  this->globals = new Frame();
  for (const auto& pair : vecFromJSArray<val>(globals)) {
    auto name = pair["name"].as<std::string>();
    this->globals->add_variable(name, Mem::From(pair["value"]));
  }
}

Sosso::~Sosso()
{
  delete this->app;
  delete this->globals;
}

CinderBlockVal Sosso::Run(std::string name, CinderBlockTuple args)
{
  auto parent = Storage::Closure(globals, std::vector<const Storage::Frame*>());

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

    Mem::Cleanup();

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

EMSCRIPTEN_BINDINGS(sosso)
{
  class_<Sosso>("Sosso")
    .function("Run", &Sosso::Run, async());
  register_type<CinderBlockVal>("{ is_success: true, data: { type: number, data: any }} | { is_success: false, error: string }");
  register_type<CinderBlockFrame>("Array<{ name: string, value: any }>");
  register_type<CinderBlockTuple>("{ type: 10, data: Array<any> }");
  register_type<ActionReport>("{ is_success: boolean, error?: string }");
}
