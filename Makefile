CC = gcc
CFLAGS = -O2 -Wall $(shell pkg-config --cflags gtk+-3.0 libwnck-3.0)
LDFLAGS = $(shell pkg-config --libs gtk+-3.0 libwnck-3.0) -lm

all: cupertino-setup cupertinoshell

cupertino-setup: src/setup_wizard.c
	$(CC) -O2 src/setup_wizard.c -o cupertino-setup $(shell pkg-config --cflags --libs gtk+-3.0)

cupertinoshell: src/main.c src/dock.c src/wallpaper.c
	$(CC) $(CFLAGS) src/main.c src/dock.c src/wallpaper.c -o cupertinoshell $(LDFLAGS)

install: all
	sudo mkdir -p /usr/local/share/cupertinoshell /usr/local/bin /usr/share/applications
	sudo cp -r assets boot lockscreen /usr/local/share/cupertinoshell/
	sudo cp cupertino-setup cupertinoshell /usr/local/bin/
	sudo chmod +x /usr/local/bin/cupertino-setup /usr/local/bin/cupertinoshell
	sudo update-desktop-database /usr/share/applications 2>/dev/null || true

clean:
	rm -f cupertino-setup cupertinoshell
