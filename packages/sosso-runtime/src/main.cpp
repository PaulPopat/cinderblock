#include "Binary/App.h"
#include "Binary/Binary.h"
#include "CinderblockException.h"
#include "Loader/FileLoader.h"
#include "Metadata/App.h"
#include "Sosso.h"
#include "Storage/Closure.h"
#include "Storage/Frame.h"
#include <iostream>
#include <thread>
#include <vector>

std::string run(const char* subject, const Metadata::App* metadata, const Sosso* sosso)
{
  auto func = metadata->find_func(subject);
  auto result = sosso->Run(func->get_id(), Mem::FromTuple(std::map<std::string, Mem>()));
  return result.serialise();
}

int main(int argc, char* argv[])
{
  using namespace std::chrono_literals;

  if (argc < 2) {
    std::cout << "A let name is required";
    return 1;
  }

  auto subject = argv[1];
  std::cout << "Running func " << subject << "\n";

  auto data = Loader::load_file(".cinder/app.block");
  auto binary = new Binary::Binary(data);
  auto metadata = new Metadata::App(binary);
  auto sosso = new Sosso(binary);

  delete binary;

  auto printable = run(subject, metadata, sosso);

  delete metadata;
  delete sosso;
  delete data;

  std::cout << printable << "\n";
  return 0;
}
