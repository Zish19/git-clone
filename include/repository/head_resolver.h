#ifndef GITCLONE_REPOSITORY_HEAD_RESOLVER_H
#define GITCLONE_REPOSITORY_HEAD_RESOLVER_H

#include <string>
#include <optional>

namespace mygit::repository {

class HeadResolver {
public:
    /**
     * Parses .git/HEAD and returns the active ref (e.g., "refs/heads/main").
     */
    std::string getCurrentRef() const;

    /**
     * Reads the current commit hash from the active ref file.
     * Returns std::nullopt if the file does not exist or is empty (e.g., initial commit).
     */
    std::optional<std::string> getCurrentCommit() const;

    /**
     * Checks if HEAD is detached (points to a commit hash instead of a branch ref).
     */
    bool isDetached() const;

    /**
     * Writes the new commit hash to the currently active branch ref.
     */
    bool updateRef(const std::string& hash);
};

} // namespace mygit::repository

#endif // GITCLONE_REPOSITORY_HEAD_RESOLVER_H
