#include "../include/CLI.h"
#include "../../filesystem/include/Filesystem.h"

#include <cstring>
#include <filesystem>
#include <memory>
#include <string>
#include <utility>
#include <iostream>
#include <sstream>

CLI::CLI() = default;

CLI::CLI(std::unique_ptr<IFilesystem> fs) {
  this->filesystem = std::move(fs);
}

std::pair<int, std::string> CLI::listen() {
  std::string input;

  // read input
  while (input.empty()) {
    if (!this->filesystem) {
      std::cout << "Filesystem doesn't exist, would you like to create one\n"; 
      std::cout << "Usage: \"format <size>\" - create new filesystem or format an existing one\n";
      std::cout << "Usage: \"exit\" - exit program\n";
      std::cout << "> ";
    } else {
      std::cout << (*this->filesystem)->currentDirectory() << "> ";
    }
    std::getline(std::cin, input);

    if (input == "exit") return {-1, ""};
  }

  // split input by spaces
  std::string command;
  std::vector<std::string> params;
  std::istringstream iss(input);
  std::string word;
  
  if (iss >> command) {
    while (iss >> word) {
      params.push_back(word);
    }
  }

  if (command == "format") {
    if (params.empty()) {
      std::cerr << "Error: format requires size parameter" << std::endl;
      return {1, "missing parameter"};
    }

    std::string sizeStr = params[0];
    std::cout << "Formatting FS with size " << sizeStr << std::endl;

    this->filesystem = Filesystem::createEmpty(sizeStr);
    return {0, "success"};
  }

  if (this->filesystem) {
    return (*this->filesystem)->executeCommand(command, params);
  }

  return {1, "No filesystem available"};
}

CLI::~CLI() {
  if (this->filesystem && *this->filesystem) {
    (*this->filesystem)->unmount();
  }
}
