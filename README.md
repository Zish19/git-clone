# GitClone++ (mygit)

A production-grade Git-like version control system built from scratch in C++20.

## Overview
This is a resume-level systems project implementing the foundational components of a version control system:
* Command Line Interface
* Repository Initialization
* Content-Addressable Object Storage
* Blob Object Model
* SHA-1 Hashing with OpenSSL

## Requirements
* C++20 compatible compiler (e.g., GCC 11+, Clang 13+, MSVC v143+)
* CMake 3.20+
* OpenSSL (3.x compatible)

## Build Instructions

1.  **Create a build directory:**
    ```bash
    mkdir build
    cd build
    ```

2.  **Configure the project with CMake:**
    ```bash
    cmake ..
    ```
    *(Note for Windows: Ensure OpenSSL is discoverable by CMake, e.g., via vcpkg or system PATH).*

3.  **Build the executable:**
    ```bash
    cmake --build .
    ```

## Usage

### Initialize a Repository
Creates the `.git` directory structure (`objects`, `refs/heads`, `HEAD`, `index`).
```bash
./mygit init
```

### Hash and Store a File
Reads a file, formats it as a Git Blob (`blob <size>\0<content>`), computes the SHA-1 hash, and stores it in the object database.
```bash
./mygit hash-object sample.txt
```
