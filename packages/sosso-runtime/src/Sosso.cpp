#include "Sosso.h"
#include "Binary/Binary.h"
#include "CinderblockException.h"
#include "Globals/GlobalFrame.h"

Sosso::Sosso(Binary::Binary* binary)
{
  this->app = new Binary::App(binary);
}

Sosso::~Sosso()
{
  delete this->app;
}

Mem Sosso::Run(std::string name, Mem args)
{
  auto parent = Storage::Closure(Globals::get_globals(), std::vector<const Storage::Frame*>());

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

  auto var = func->exec(closure, args);

  Mem::Cleanup();

  return var;
}
