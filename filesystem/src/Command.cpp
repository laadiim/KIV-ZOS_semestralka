#include "../include/Command.h"

#include <iostream>
#include <string>
Command::Command(IFilesystem& fs, std::string name, int paramCount)
       : _fs(fs), _name(std::move(name)), _paramCount(paramCount) {
   }

MkdirCommand::MkdirCommand(IFilesystem& fs) : Command(fs, "mkdir", 1) {}
CdCommand::CdCommand(IFilesystem& fs) : Command(fs, "cd", 1) {}

std::pair<int, std::string> MkdirCommand::execute(std::vector<std::string> params) {
  if (params.size() != this->_paramCount) return {1, "Incorrect number of parameters.\nUsage: \"mkdir <directory-name>\""};
  std::cout << "Executing command: \"mkdir " << params[0] << "\"" << std::endl;
  return {0, "Directory " + params[0] + " created"};
}

std::pair<int, std::string> CdCommand::execute(std::vector<std::string> params) {
  if (params.size() != this->_paramCount) return {1, "Incorrect number of parameters.\nUsage: \"mkdir <directory-name>\""};
  std::cout << "Executing command: \"cd " << params[0] << "\"" << std::endl;
  return {0, "Directory changed to " + params[0]};
}
