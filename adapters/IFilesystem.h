#pragma once
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

class IFilesystem {
public:
  virtual ~IFilesystem() = default;

  /**
   * executes command to filesystem
   * 
   * @param command - command to execute
   * @param params - parameters for command
   *
   * @returns pair<int, string> - return code and value from executed command
   */
  virtual std::pair<int, std::string> executeCommand(
      std::string_view command, 
      const std::vector<std::string>& params) = 0;

  /**
   * mounts selected filesystem stored in filepath
   *
   * @param path - path to the filesystem
   *
   * @returns unique_ptr to filesystem instance
   *
   * @throws NotFoundException - file not found
   */
  static std::unique_ptr<IFilesystem> mount(std::string_view path);

  /**
   * creates selected filesystem and stores in file on filepath
   *
   * @param path - path to the filesystem
   *
   * @returns unique_ptr to filesystem instance
   *
   * @throws InvalidFilenameException - file couldn't be created
   */
  static std::unique_ptr<IFilesystem> createEmpty(std::string_view path);

  /**
   * unmounts filesystem
   */
  virtual void unmount() = 0;

  /**
   * returns current active directory
   */
  virtual std::string currentDirectory() const = 0;
};
