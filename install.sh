#!/bin/bash
set -e
DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$DIR"

echo "=== CupertinoShell Installer ==="
if command -v dnf >/dev/null 2>&1; then
    sudo dnf install -y gcc make gtk3-devel libwnck3-devel cairo-devel glib2-devel plymouth-plugin-script python3-cairo
elif command -v apt >/dev/null 2>&1; then
    sudo apt update && sudo apt install -y build-essential libgtk-3-dev libwnck-3-dev libcairo2-dev libglib2.0-dev plymouth-themes python3-cairo
fi

make clean && make && sudo make install

cat << 'DESK' | sudo tee /usr/share/applications/cupertino-setup.desktop > /dev/null
[Desktop Entry]
Type=Application
Name=CupertinoShell Setup Assistant
Comment=Configure macOS Boot Screen, Lock Screen, Top Bar & Dock
Exec=/usr/local/bin/cupertino-setup
Icon=/usr/local/share/cupertinoshell/assets/setup_icon.svg
Categories=Settings;System;
Terminal=false
DESK

cat << 'DESK2' | sudo tee /usr/share/applications/cupertinoshell.desktop > /dev/null
[Desktop Entry]
Type=Application
Name=CupertinoShell Desktop
Comment=Start macOS-inspired Top Menu Bar & 60 FPS Cairo Dock
Exec=/usr/local/bin/cupertinoshell
Icon=/usr/local/share/cupertinoshell/assets/setup_icon.svg
Categories=System;Utility;
Terminal=false
DESK2

echo "Launching CupertinoShell Setup Assistant..."
/usr/local/bin/cupertino-setup &
