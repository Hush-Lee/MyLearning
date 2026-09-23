#!/bin/bash
# Parse the project with CodeCompass
set -e

PROJECT_DIR="$(cd "$(dirname "$0")" && pwd)"
WORKSPACE="${PROJECT_DIR}/.codecompass-workspace"
COMPILE_DB="${PROJECT_DIR}/build/compile_commands.json"

if [ ! -f "$COMPILE_DB" ]; then
    echo "Error: compile_commands.json not found at $COMPILE_DB"
    echo "Please build the project with cmake -DCMAKE_EXPORT_COMPILE_COMMANDS=ON first."
    exit 1
fi

echo "Parsing project..."
docker compose run --rm codecompass-parser

echo "Done! Start the server with: docker compose up -d"
