#ifndef GITCLONE_REPOSITORY_REPOSITORY_H
#define GITCLONE_REPOSITORY_REPOSITORY_H

namespace mygit::repository {

class Repository {
public:
    /**
     * Initializes a new Git repository in the current directory.
     * Creates:
     * - .git/objects/
     * - .git/refs/heads/
     * - .git/HEAD
     * - .git/index
     * Returns true on success, false on failure.
     */
    bool init();

    /**
     * Checks if the current directory is a valid Git repository.
     */
    bool exists() const;
};

} // namespace mygit::repository

#endif // GITCLONE_REPOSITORY_REPOSITORY_H
