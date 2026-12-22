#include "Register.h"
#include <map>

auto map = std::map<void*, unsigned int>();

void MemPool::reference(void* subject)
{
  if (auto existing = map.find(subject); existing != map.end()) {
    map[subject] = existing->second + 1U;
  } else {
    map[subject] = 1U;
  }
}

void MemPool::unreference(void* subject)
{
  if (auto existing = map.find(subject); existing != map.end()) {
    if (existing->second <= 1U) {
      map.erase(subject);
      delete subject;
    } else {
      map[subject] = existing->second - 1U;
    }
  }
}
