#pragma once

#include <string>
#include <utility>
#include <vector>
#include "../../adapters/IFilesystem.h"

class Filesystem : public IFilesystem {
public:
  std::pair<int, std::string> executeCommand(
      std::string_view command,
      const std::vector<std::string>& params) override;

  static std::unique_ptr<IFilesystem> mount(std::string_view path);
  static std::unique_ptr<IFilesystem> createEmpty(std::string_view path);

  void unmount() override;
  std::string currentDirectory() const override;

  Filesystem() = default;

private:
  std::string _filepath;
};
