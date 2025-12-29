#!/bin/bash
read -p "Enter proxy username: " PROXY_USER
read -s -p "Enter proxy password: " PROXY_PASS
echo ""

export PROXY_USER
export PROXY_PASS

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
COMMANDS_FILE="$SCRIPT_DIR/test_commands.sh"

if [ ! -f "$COMMANDS_FILE" ]; then
    echo "Error: $COMMANDS_FILE not found!"
    exit 1
fi

echo "Running tests from $COMMANDS_FILE with username: $PROXY_USER"
echo "==================================="

while IFS= read -r cmd || [ -n "$cmd" ]; do
    [[ -z "$cmd" || "$cmd" =~ ^# ]] && continue

    echo -e "\n===================="
    echo "Running command: $cmd"
    echo "--------------------"
    eval "$cmd"

    echo -e "\n====================\n"
done < "$COMMANDS_FILE"

echo "All tests completed."
