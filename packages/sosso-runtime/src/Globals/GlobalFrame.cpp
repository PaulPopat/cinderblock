#include "GlobalFrame.h"
#include "console.h"
#include "filesystem.h"
#include "net.h"

using namespace Storage;

Frame* globals;

Frame* Globals::get_globals()
{
  if (globals == nullptr) {
    globals = new Frame();
    globals->add_variable("sosso_console_log", Mem::FromPipeable(console_log, false));
    globals->add_variable("sosso_filesystem_read", Mem::FromPipeable(filesystem_read, false));
    globals->add_variable("sosso_net_tcp_listen", Mem::FromPipeable(net_tcp_listen, false));
  }

  return globals;
}
