# Timber-Enhanced

This project builds the `Timber-Enhanced` SFML 2 game. CMake stages the
graphics, font, and sound directories beside the executable. Build and run the
game from its output directory so its relative asset paths resolve.

At launch, the game uses the active desktop resolution and preserves its 16:9
1920×1080 layout. On a 640×480 display, the scene is scaled to 640×360 with
60-pixel black bars at the top and bottom. Change the desktop display mode
before launching to switch resolutions; the game has no in-game resolution
selector.

## Build and run on x86_64

Install the native compiler, CMake, and SFML development package for the host.

On Fedora/Nobara:

```sh
sudo dnf install gcc-c++ cmake make SFML-devel
```

On Debian/Ubuntu:

```sh
sudo apt update
sudo apt install build-essential cmake libsfml-dev
```

Then, on either distribution:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target Timber-Enhanced
cd build
./Timber-Enhanced
```

The executable and its `graphics/`, `fonts/`, and `sound/` assets are in
`build/`. The VS Code build task also builds this target.

## Build on Raspberry Pi 5 over SSH

Transfer the source and build it directly on the Pi. This produces a binary for
the Pi's own ARM64 system and uses the SFML libraries installed there.

### Prepare Raspberry Pi OS

These instructions assume 64-bit Raspberry Pi OS (`uname -m` reports
`aarch64`). On the Pi, install the compiler, Make, CMake, SFML development
package, rsync, and SSH server:

```sh
sudo apt update
sudo apt install build-essential cmake libsfml-dev rsync openssh-server
sudo systemctl enable --now ssh
uname -m
```

`libsfml-dev` supplies the headers needed to compile and the matching SFML
runtime libraries and dependencies. No separate SFML runtime package
installation is needed. This source uses SFML 2; check that the Raspberry Pi OS
repositories provide SFML 2 (`cmake` should report an SFML 2.x version). An
SFML 3-only installation is not source-compatible without porting the game.

### Sync the source and build remotely

The x86_64 host needs rsync and an SSH client. Install them if needed.

On Fedora/Nobara:

```sh
sudo dnf install rsync openssh-clients
```

On Debian/Ubuntu:

```sh
sudo apt update
sudo apt install rsync openssh-client
```

From the project root on the host, set `PI_HOST` to the Pi's SSH user and
hostname or IP address. `PI_DIR` is the project directory on the Pi:

```sh
export PI_HOST=pi@raspberrypi.local
export PI_DIR=/home/pi/timber-enhanced

ssh "$PI_HOST" "mkdir -p '$PI_DIR'"
rsync -av --info=progress2 --human-readable --stats \
  --exclude='/build/' \
  --exclude='/Timber/build/' \
  --exclude='/.git/' \
  --exclude='/.vscode/' \
  ./ "$PI_HOST:$PI_DIR/"
ssh "$PI_HOST" "cd '$PI_DIR' &&
  cmake -S . -B build -G 'Unix Makefiles' -DCMAKE_BUILD_TYPE=Release &&
  make -C build -j2 Timber-Enhanced"
```

Rsync transfers changed source and asset files while skipping the local build
outputs and editor/version-control metadata. CMake generates Makefiles, and
`make` builds the executable on the Pi. The executable and staged asset
directories are in `"$PI_DIR/build"` on the Pi. To update the game, repeat the
rsync and remote build commands.

### Run the game

Run the game from a terminal in the Pi's graphical desktop session:

```sh
cd /home/pi/timber-enhanced/build
./Timber-Enhanced
```

If you set a different `PI_DIR`, use its `build` subdirectory instead.
The game opens a fullscreen SFML window and uses audio. Building over SSH works
without a display, but launching it in a normal SSH shell generally does not
have access to the Pi desktop's display or audio session.

If the game reports missing shared libraries, check its runtime dependencies on
the Pi:

```sh
ldd /home/pi/timber-enhanced/build/Timber-Enhanced
```

Install missing dependencies from the Raspberry Pi OS repositories; do not copy
shared libraries from the x86_64 host.
