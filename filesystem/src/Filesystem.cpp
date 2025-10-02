#include "../include/Filesystem.h"
#include <algorithm>
#include <iostream>
#include <memory>
#include <vector>

std::string join(const std::vector<std::string>& parts, char delimiter) {
    std::string result;
    for (size_t i = 0; i < parts.size(); ++i) {
        result += parts[i];
        if (i + 1 < parts.size()) {
            result += delimiter;
        }
    }
    return result;
}

std::pair<int, std::string> Filesystem::executeCommand(
    std::string command,
    const std::vector<std::string>& params) {
  std::cout << "executing " << command << " with parameters: " << join(params, ',') << std::endl;
  auto it = commandMap.find(command);
  if (it == this->commandMap.end()) return {1, "Unknown command"};
  else return it->second->execute(params);
}

std::unique_ptr<IFilesystem> Filesystem::mount(std::string_view path) {
  auto fs = std::make_unique<Filesystem>();
  fs->_filepath = path;
  fs->setCommands();
  return fs;
}

std::unique_ptr<IFilesystem> Filesystem::createEmpty(std::string_view path) {
  auto fs = std::make_unique<Filesystem>();
  fs->_filepath = path;
  fs->setCommands();
  return fs;
}

void Filesystem::unmount() {
  std::cout << "unmounting..." << std::endl;
}

std::string Filesystem::currentDirectory() const {
  return "current/directory/";
}

void Filesystem::setCommands() {
  this->commandMap.emplace("cd", std::make_unique<CdCommand>(*this));
  this->commandMap.emplace("mkdir", std::make_unique<MkdirCommand>(*this));
}
