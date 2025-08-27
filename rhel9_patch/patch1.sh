#!/usr/bin/bash

# check if lc3tools works
if lc3sim -h >/dev/null 2>&1; then
  echo "lc3sim works, skipping patch"
  return
fi

module load lc3tools

# check if default ews lc3tools was patched
if lc3sim -h >/dev/null 2>&1; then
  echo "default module seems to be patched, skipping patch"
  echo "be sure to run \"module load lc3tools\" before using lc3sim"
  return
fi

INSTALL_ROOT="$HOME/.local/share"
mkdir -p "$INSTALL_ROOT"

echo "Copying lc3tools to $INSTALL_ROOT"
cp -r /software/lc3tools-12/ "$INSTALL_ROOT" >/dev/null 2>&1

OLD_DIR="$(pwd)"
LC3TOOLS_SRC_ROOT="$INSTALL_ROOT/lc3tools-12/src/lc3tools"
LC3TOOLS_BIN_ROOT="$INSTALL_ROOT/lc3tools-12/bin"
cd "$LC3TOOLS_SRC_ROOT" || {
  echo "Error: Failed to change directory to $LC3TOOLS_SRC_ROOT" >&2
  return
}

# reconfigure and rebuild from source stored on ews
./configure
make >build.log 2>&1

echo "updating binaries in $LC3TOOLS_BIN_ROOT"
rm -f "$LC3TOOLS_BIN_ROOT/"{lc3as,lc3convert,lc3sim,lc3sim-tk}
cp lc3as lc3convert lc3sim lc3sim-tk "$LC3TOOLS_BIN_ROOT" >/dev/null 2>&1

# add to PATH if not present
if [[ ":$PATH:" != *"$LC3TOOLS_BIN_ROOT"* ]]; then
  echo "exporting lc3tools to PATH"
  export PATH="$LC3TOOLS_BIN_ROOT:$PATH"
fi

echo "removing old lc3tools from PATH"
export PATH=$(echo ":$PATH:" | sed "s;:/software/lc3tools-12/bin:;:;g" | sed 's/^://;s/:$//')

cd "$OLD_DIR" || {
  echo "Error: Failed to restore working directory" >&2
  return
}

if ! lc3sim -h >/dev/null 2>&1; then
  echo "Patch failed, contact course staff via Edstem"
else
  echo "Patch successful"
fi
