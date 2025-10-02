#include <cstdlib>

#include <memory>
#include "cli/include/CLI.h"

int main (int argc, char *argv[]) {
  auto cli = std::make_unique<CLI>();
  while (true) {
    auto response = cli->listen();
    if (response.first == -1) break;
  }
  return EXIT_SUCCESS;
}
