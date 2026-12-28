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

Mem parse_args(int argc, char* argv[])
{
  auto error_message = "All args must start with --, then have a name, then have =, then have a value in quotes.";
  auto result = std::map<std::string, Mem>();

  for (auto i = 2U; i < argc; i++) {
    auto entry = std::string(argv[i]);

    if (entry[0] != '-' || entry[1] != '-') {
      throw CinderblockException(error_message);
    }

    std::string name = "";
    auto c = 2U;
    while (entry[c] != '=') {
      name += entry[c];
      c += 1U;

      if (entry[c] == '\0') {
        throw CinderblockException(error_message);
      }
    }

    c += 1U;
    std::string value = "";

    if (entry[c] == '"') {
      c += 1U;
    }

    while (entry[c] != '"' && entry[c] != '\0') {
      value += entry[c];
      c += 1U;
    }

    result[name] = Mem::FromString(value);
  }

  return Mem::FromTuple(result);
}

std::string run(const char* subject, Mem args, const Metadata::App* metadata, const Sosso* sosso)
{
  auto func = metadata->find_func(subject);
  auto result = sosso->Run(func->get_id(), args);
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

  auto data = Loader::load_file(".cinder/app.block");
  auto binary = new Binary::Binary(data);
  auto metadata = new Metadata::App(binary);
  auto sosso = new Sosso(binary);

  delete binary;

  auto printable = run(subject, parse_args(argc, argv), metadata, sosso);

  delete metadata;
  delete sosso;
  delete data;

  std::cout << printable << "\n";
  return 0;
}
