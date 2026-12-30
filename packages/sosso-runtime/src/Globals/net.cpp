#include "net.h"
#include <cstring>
#include <iostream>
#include <memory>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <sys/types.h>
#include <thread>
#include <unistd.h>

constexpr unsigned int BUFFER_SIZE = 1024;

Mem Globals::net_tcp_listen(const Mem& props)
{
  auto props_struct = props.get_struct();
  auto port = props_struct["port"].get_int();

  auto server_fd = socket(AF_INET, SOCK_STREAM, 0);

  if (server_fd == 0) {
    return Mem::FromBool(false);
  }

  struct sockaddr_in address;
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(port);
  socklen_t addrlen = sizeof(address);

  if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
    return Mem::FromBool(false);
  }

  if (listen(server_fd, 3) < 0) {
    return Mem::FromBool(false);
  }

  auto should_continue = true;

  for (const auto& part : props_struct) {
    if (part.first == "on_listening") {
      auto input = std::map<std::string, Mem>();
      input["port"] = Mem::FromInt(port);
      input["close"] = Mem::FromPipeable(
        [should_continue](const Mem& mem) mutable {
          should_continue = false;

          return Mem::Null();
        },
        false
      );

      part.second.operate_invoke(Mem::FromTuple(input));
    }
  }

  while (should_continue) {
    auto new_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen);

    if (new_socket < 0) {
      continue;
    }

    auto on_connection = props_struct["_s"];
    auto thread = std::thread([new_socket, on_connection]() {
      auto should_close = false;
      auto input = std::map<std::string, Mem>();

      input["close"] = Mem::FromPipeable(
        [should_close, new_socket](const Mem& mem) mutable {
          auto data = mem.get_struct()["_s"].get_string();
          send(new_socket, data.c_str(), data.length(), 0);

          should_close = true;
          close(new_socket);

          return Mem::Null();
        },
        false
      );

      input["listen"] = Mem::FromPipeable(
        [should_close, new_socket](const Mem& mem) {
          auto handler = mem.get_struct()["_s"];

          auto buffer = new char[BUFFER_SIZE]();

          while (!should_close) {
            std::string data = "";
            bzero(buffer, BUFFER_SIZE);
            auto valread = read(new_socket, buffer, BUFFER_SIZE);
            for (ssize_t i = 0; i < valread; i++) {
              data += buffer[i];
            }

            auto handler_input = std::map<std::string, Mem>();
            handler_input["_s"] = Mem::FromString(data);
            handler.operate_invoke(Mem::FromTuple(handler_input));
          }

          delete[] buffer;

          return Mem::Null();
        },
        false
      );

      input["send"] = Mem::FromPipeable(
        [new_socket](const Mem& mem) {
          auto data = mem.get_struct()["_s"].get_string();

          send(new_socket, data.c_str(), data.length(), 0);

          return Mem::Null();
        },
        false
      );

      on_connection.operate_invoke(Mem::FromTuple(input));
    });

    thread.detach();
  }

  close(server_fd);

  return Mem();
}
