#include "Binary/Binary.h"
#include "Func.h"

namespace Metadata {
class App {
  public:
  App(Binary::Binary* binary);
  ~App();

  const Func* find_func(std::string name) const;

  private:
  std::vector<const Func*> funcs;
};
}
