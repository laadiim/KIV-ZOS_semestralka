#pragma once

#include "../../adapters/IFilesystem.h"
#include <memory>
#include <optional>
#include <string>
#include <vector>

/**
 * User Interface console
 */
class CLI {
public:
    /**
     * Prompts user for input and executes the command on the filesystem
     *
     * @return Result of the command execution (return code and output)
     * @throws std::runtime_error if filesystem is not initialized
     */
    std::pair<int, std::string> listen();

    /**
     * Creates instance of CLI with already existing IFilesystem instance
     *
     * @param filesystem - IFilesystem instance
     * @throws std::runtime_error if filesystem is null
     */
    CLI(std::unique_ptr<IFilesystem>);

    /**
     * Creates instance of CLI without filesystem, prompts user to create or mount one
     */
    CLI();

    /**
     * CLI destructor, unmounts the filesystem
     */
    ~CLI();

private:
    std::optional<std::unique_ptr<IFilesystem>> filesystem;
};
