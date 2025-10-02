#include "../../adapters/IFilesystem.h"
#include <string>
#include <vector>
class Command {
public:
  Command(IFilesystem& fs, std::string name, int paramCount);

  ~Command() = default;

  virtual std::pair<int, std::string> execute(std::vector<std::string> params) = 0;

protected:
  std::string _name;
  int _paramCount;
  IFilesystem& _fs;
};

class MkdirCommand : public Command {
public:
  std::pair<int, std::string> execute(std::vector<std::string> params) override;

  MkdirCommand(IFilesystem& fs);
};

class CdCommand : public Command {
public:
  std::pair<int, std::string> execute(std::vector<std::string> params) override;

  CdCommand(IFilesystem& fs);
};


