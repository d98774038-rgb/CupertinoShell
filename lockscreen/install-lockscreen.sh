#!/bin/bash
set -e
DEST="/usr/share/sddm/themes/cupertinoshell"
echo "Installing CupertinoShell macOS Lock Screen (SDDM)..."

sudo mkdir -p "$DEST"
sudo cp Main.qml theme.conf "$DEST/"

# Use active era wallpaper if generated, otherwise generate Tahoe wallpaper
WALL="$HOME/.cache/cupertinoshell/era_3.png"
if [ -f "$WALL" ]; then
    sudo cp "$WALL" "$DEST/wallpaper.png"
elif [ -f "../boot/out/logo_era_3.png" ]; then
    sudo cp "../boot/out/logo_era_3.png" "$DEST/wallpaper.png"
fi

sudo mkdir -p /etc/sddm.conf.d
cat << 'SDDMEOF' | sudo tee /etc/sddm.conf.d/cupertinoshell.conf > /dev/null
[Theme]
Current=cupertinoshell
SDDMEOF

echo "macOS Lock Screen installed! Previewing for 5 seconds..."
timeout 5 sddm-greeter --test-mode --theme "$DEST" 2>/dev/null || echo "Installed! Will appear on next logout/reboot."
