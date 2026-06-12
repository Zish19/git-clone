# GitClone++

**GitClone++** is a highly capable, standalone version control system written from scratch in **C++20**. Designed as a foundational systems engineering project, it implements the exact architectural concepts and content-addressable storage model underlying real Git.

## Architecture

GitClone++ strongly mirrors the actual layered architecture of Git, enforcing a strict separation between the user-facing Porcelain layer and the low-level object storage Plumbing layer.

```mermaid
graph TD
    CLI[CLI Porcelain] --> Cmd[Commands Layer]
    Cmd --> Repo[Repository Layer]
    Repo --> Index[.git/index Staging Area]
    Repo --> Storage[Object Storage Plumbing]
    Storage -.-> Blobs[Blob Objects]
    Storage -.-> Trees[Tree Objects]
    Storage -.-> Commits[Commit Objects]
```

## Key Engineering Concepts

This project demonstrates strong systems programming patterns and modern C++ fundamentals:

* **Content-Addressable Storage:** Files are not stored by their filenames, but entirely by the `SHA-1` hashes of their binary contents. 
* **The Git Object Model:** Implements proper deserialization and serialization for Git's core primitives: `blobs`, `trees`, and `commits`. Object headers (e.g., `blob <size>\0`) are systematically written and stripped during I/O.
* **Staging / Index Design:** Features a dedicated staging index (`.git/index`) operating as an intermediary caching layer between the physical working directory and the persistent repository snapshot.
* **Branch References:** Dynamically resolves symbolic branch pointers (`ref: refs/heads/main`) and seamlessly handles detached HEAD states directly.
* **Working Tree Restoration:** `Checkout` performs surgical multi-file operations. It compares existing index metadata to disk, identifies untracked conflicts (aborting to prevent data loss), actively removes obsolete tracked files, and finally restores target blobs seamlessly.
* **3-Way Reconciliation Status Engine:** Features a high-performance status engine that triangulates state between the physical `Working Directory`, the `Staging Index`, and the `HEAD Tree` to perfectly categorize files into `staged`, `modified`, `deleted`, and `untracked`.

## Supported Commands

```bash
# Initialize a new repository
mygit init

# Hash a raw file and output its SHA-1 (plumbing)
mygit hash-object <file>

# Stage files for commit (supports recursive directory additions)
mygit add <file|.>

# Snapshot the staging area into a permanent commit
mygit commit -m "<message>"

# Traverse history via parent hashes
mygit log

# Branching
mygit branch          # list all branches
mygit branch <name>   # create a new branch

# Switch working tree contexts safely
mygit checkout <branch>

# Inspect repository state
mygit status
```

## Build Instructions (Windows)

This project requires **OpenSSL** for SHA-1 hashing. The easiest way to build on Windows is using `vcpkg`.

1. Install `vcpkg` and run:
   ```bash
   vcpkg install openssl:x64-windows
   ```
2. Build with CMake:
   ```bash
   cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake
   cmake --build build --config Release
   ```

## Limitations & Simplifications (MVP)

While structurally accurate, this MVP diverges from production Git in a few ways for simplicity:
* **Flattened Tree Snapshot:** Instead of a deeply recursive hierarchy of `Tree` objects wrapping other `Tree` objects, our `Tree` stores a completely flattened list of paths (`src/utils/file.cpp`).
* **Line-based Diffing:** We do not currently compute or display `mygit diff` patches.
* **Packfiles:** Objects are stored strictly loose inside `.git/objects/`. Packfile compression is not implemented.

## Future Roadmap

* **`mygit diff`:** Implement a Longest Common Subsequence (LCS) or Myers diff algorithm for line-by-line inspection.
* **Detached Checkout:** Fully support checking out a raw commit hash rather than just branch names.
* **`mygit rebase` / `merge`:** Complex DAG traversals and 3-way conflict resolution.
