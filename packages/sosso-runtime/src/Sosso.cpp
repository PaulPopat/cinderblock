#include "Sosso.h"
#include "Binary/Binary.h"
#include "CinderblockException.h"
#include "Globals/GlobalFrame.h"

Sosso::Sosso(Binary::Binary* binary)
{
  this->metadata = new Metadata::App(binary);
  this->app = new Binary::App(binary);
}

Sosso::~Sosso()
{
  delete this->app;
}

Mem Sosso::run(std::string name, Mem args) const
{
  return this->run(this->metadata->find_func(name), args);
}

Mem Sosso::run(const Metadata::Func* meta_func, Mem args) const
{
  auto parent = Storage::Closure(Globals::get_globals(this), std::vector<const Storage::Frame*>());

  auto func = app->find(meta_func->get_id());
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

  return func->exec(closure, args);
}

std::vector<const Metadata::Func*> Sosso::find_funcs_with_tag(std::string tag_name) const
{
  return this->metadata->find_funcs_with_tag(tag_name);
}

std::vector<const Metadata::Func*> Sosso::find_funcs_with_tag_of(std::string tag_name, std::string tag_value) const
{
  return this->metadata->find_funcs_with_tag_of(tag_name, tag_value);
}
