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

  auto func = metadata->find_func(argv[1]);
  sosso->Run(func->get_id(), Mem::FromTuple(std::map<std::string, Mem>()));
  Mem::Cleanup();

  while (!Mem::IsDone()) {
    std::this_thread::sleep_for(200ms);
    Mem::Cleanup();
  }

  delete metadata;
  delete sosso;
  delete data;

  return 0;
}
