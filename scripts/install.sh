#!/usr/bin/env bash
set -euo pipefail
repo="$(cd "$(dirname "$0")/.." && pwd)"
mkdir -p "$HOME/.local/bin"
ln -sf "$repo/moonlander" "$HOME/.local/bin/moonlander"
command -v zapp >/dev/null || [ -x "$HOME/.cargo/bin/zapp" ] || cargo install --git https://github.com/zsa/zapp zapp
if [ "$(uname)" = Linux ] && ! ls /etc/udev/rules.d/*zsa* >/dev/null 2>&1; then
  echo "Flashing needs the udev rules once:"
  echo "sudo cp $repo/udev/50-zsa.rules /etc/udev/rules.d/ && sudo udevadm control --reload-rules && sudo udevadm trigger"
fi
