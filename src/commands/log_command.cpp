#include "commands/log_command.h"
#include "repository/head_resolver.h"
#include "objects/commit.h"
#include "utils/file_utils.h"

#include <iostream>
#include <filesystem>
#include <ctime>
#include <iomanip>

namespace mygit::commands {

bool LogCommand::execute() {
    repository::HeadResolver head_resolver;
    std::optional<std::string> current_hash = head_resolver.getCurrentCommit();

    if (!current_hash) {
        std::cerr << "fatal: your current branch '" << head_resolver.getCurrentRef() << "' does not have any commits yet\n";
        return false;
    }

    while (current_hash) {
        std::string hash = current_hash.value();
        if (hash.length() != 40) {
            std::cerr << "fatal: invalid object hash " << hash << "\n";
            return false;
        }

        std::filesystem::path object_path = std::filesystem::path(".git") / "objects" / hash.substr(0, 2) / hash.substr(2);
        auto content_opt = utils::readFile(object_path);
        
        if (!content_opt) {
            std::cerr << "fatal: could not read object " << hash << "\n";
            return false;
        }

        auto commit = objects::Commit::parse(content_opt.value());
        if (!commit) {
            std::cerr << "fatal: object " << hash << " is not a valid commit\n";
            return false;
        }

        // Format timestamp
        std::time_t ts = commit->getTimestamp();
        struct tm* tm_info = std::localtime(&ts);
        char date_buffer[80];
        std::strftime(date_buffer, sizeof(date_buffer), "%a %b %d %Y %H:%M:%S", tm_info);

        // Print log entry
        std::cout << "commit " << hash << "\n";
        std::cout << "Author: " << commit->getAuthor() << "\n";
        std::cout << "Date:   " << date_buffer << "\n\n";
        std::cout << "    " << commit->getMessage() << "\n\n";

        current_hash = commit->getParentHash();
    }

    return true;
}

} // namespace mygit::commands
