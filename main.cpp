#include <cstdlib>

#include <memory>
#include <iostream>
#include "cli/include/CLI.h"

int main (int argc, char *argv[]) {
  auto cli = std::make_unique<CLI>();
  while (true) {
    auto response = cli->listen();
    if (response.first == -1) break;
    std::cout << response.second << std::endl;
  }
  return EXIT_SUCCESS;
}
