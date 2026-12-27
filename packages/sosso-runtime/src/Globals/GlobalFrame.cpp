#include "GlobalFrame.h"
#include "console.h"

using namespace Storage;

Frame* globals;

Frame* Globals::get_globals()
{
  if (globals == nullptr) {
    globals = new Frame();
    globals->add_variable("console_log", Mem::FromPipeable(console_log, false));
  }

  return globals;
}
