#include "GlobalFrame.h"
#include "Sosso.h"
#include "app.h"
#include "array.h"
#include "console.h"
#include "filesystem.h"
#include "net.h"
#include "string.h"

using namespace Storage;

Frame* globals;

Frame* Globals::get_globals(const Sosso* sosso)
{
  if (globals == nullptr) {
    globals = new Frame();
    globals->add_variable("sosso_console_log", Mem::FromPipeable(console_log, false));
    globals->add_variable("sosso_filesystem_read", Mem::FromPipeable(filesystem_read, false));
    globals->add_variable("sosso_net_tcp_listen", Mem::FromPipeable(net_tcp_listen, false));
    globals->add_variable("sosso_array_length", Mem::FromPipeable(array_length, false));
    globals->add_variable("sosso_string_fromCharArray", Mem::FromPipeable(string_fromCharArray, false));

    globals->add_variable(
      "sosso_app_withTagOf",
      Mem::FromPipeable(
        [sosso](const Mem& args) {
          return app_withTagOf(sosso, args);
        },
        false
      )
    );
    globals->add_variable(
      "sosso_app_withTag",
      Mem::FromPipeable(
        [sosso](const Mem& args) {
          return app_withTag(sosso, args);
        },
        false
      )
    );
  }

  return globals;
}
