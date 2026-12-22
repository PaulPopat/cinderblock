#pragma once

#include "../Storage/Variable.h"
#include "Binary.h"
#include <functional>

using namespace Storage;

namespace Binary {
class Shape {
  public:
  static Shape Parse(Binary& binary);
  static void Register(char identifier, std::function<Shape(Binary& binary)> init);
  virtual ~Shape() { }

  virtual const int get_end() const;
  virtual const bool matches(const Variable& subject) const;
};
}
