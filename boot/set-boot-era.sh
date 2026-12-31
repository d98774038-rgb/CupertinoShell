#!/bin/bash
ERA=${1:-3}
THEME_DIR="/usr/share/plymouth/themes/cupertinoshell"
USER_LOGO="$HOME/.config/cupertinoshell/boot-logo.png"

sudo mkdir -p "$THEME_DIR"
sudo cp out/*.png cupertinoshell.plymouth cupertinoshell.script "$THEME_DIR/"

# Use custom user logo if present, otherwise use era default
if [ -f "$USER_LOGO" ]; then
    sudo cp "$USER_LOGO" "$THEME_DIR/active_logo.png"
else
    sudo cp "$THEME_DIR/logo_era_${ERA}.png" "$THEME_DIR/active_logo.png"
fi

# Generate 1x1 or 2x2 flag image so Plymouth script knows if Era 0 (Silver Classic) is active
python3 -c "import cairo; s=cairo.ImageSurface(cairo.FORMAT_ARGB32, 1 if $ERA==0 else 2, 1); s.write_to_png('/tmp/mode_flag.png')"
sudo mv /tmp/mode_flag.png "$THEME_DIR/mode_flag.png"

sudo plymouth-set-default-theme -R cupertinoshell
echo "Boot screen set to Era $ERA and initramfs updated!"
