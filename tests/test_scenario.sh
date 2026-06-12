#!/bin/bash

# E2E Testing Script for GitClone++
# Run this inside an empty test directory.
# Assumes 'mygit' executable is in your PATH or in the same directory.

MYGIT="../build/mygit.exe"
if [ ! -f "$MYGIT" ]; then
    MYGIT="./mygit"
fi

echo "--- Starting GitClone++ E2E Test ---"

echo "[1] Initializing repository..."
$MYGIT init

echo "[2] Checking initial status..."
$MYGIT status

echo "[3] Creating untracked files..."
echo "Hello World" > hello.txt
echo "Test data" > test.txt
$MYGIT status

echo "[4] Staging files..."
$MYGIT add hello.txt
$MYGIT status

echo "[5] Committing..."
$MYGIT commit -m "First commit"
$MYGIT log

echo "[6] Branching..."
$MYGIT branch feature
$MYGIT checkout feature

echo "[7] Modifying tracked file and adding new one..."
echo "Modified Hello World" > hello.txt
echo "Feature data" > feature.txt
$MYGIT add .
$MYGIT status

echo "[8] Committing to feature branch..."
$MYGIT commit -m "Feature commit"

echo "[9] Checking out main branch..."
$MYGIT checkout main
$MYGIT status
cat hello.txt

echo "[10] Deleting a file (Staged Deletion test)..."
rm hello.txt
$MYGIT add hello.txt
$MYGIT status

echo "--- E2E Test Complete ---"
