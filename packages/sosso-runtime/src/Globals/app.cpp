#include "app.h"

Mem build(const Sosso* sosso, const std::vector<const Metadata::Func*>& funcs)
{
  auto result = std::vector<Mem>();
  for (const auto& func : funcs) {
    result.push_back(
      Mem::FromPipeable(
        [func, sosso](const Mem& args) {
          return sosso->run(func, args);
        },
        false
      )
    );
  }

  return Mem::FromArray(result);
}

Mem Globals::app_withTagOf(const Sosso* sosso, const Mem& props)
{
  auto value = props.get_struct()["_s"].get_string();
  auto key = props.get_struct()["key"].get_string();

  return build(sosso, sosso->find_funcs_with_tag_of(key, value));
}

Mem Globals::app_withTag(const Sosso* sosso, const Mem& props)
{
  auto key = props.get_struct()["_s"].get_string();

  return build(sosso, sosso->find_funcs_with_tag(key));
}
