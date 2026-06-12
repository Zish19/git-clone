#ifndef GITCLONE_UTILS_FILE_UTILS_H
#define GITCLONE_UTILS_FILE_UTILS_H

#include <string>
#include <filesystem>
#include <optional>

namespace mygit::utils {

/**
 * Reads the entire contents of a file into a string.
 * Returns std::nullopt if the file cannot be read.
 */
std::optional<std::string> readFile(const std::filesystem::path& path);

/**
 * Writes the given string data to a file in binary mode.
 * Creates parent directories if they do not exist.
 * Returns true on success, false otherwise.
 */
bool writeBinaryFile(const std::filesystem::path& path, const std::string& data);

} // namespace mygit::utils

#endif // GITCLONE_UTILS_FILE_UTILS_H
