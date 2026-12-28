# ESKIMO Fishing Trip: Linux / SDL3 port

This port uses only free software:

| Original (Win32)        | Port                                        |
|-------------------------|---------------------------------------------|
| Win32 window + WGL      | SDL3 window + OpenGL (compatibility profile) |
| Win32 setup dialog      | command-line options                         |
| FMOD                    | SDL3 audio streams + libmpg123 (MP3)         |
| Intel JPEG Library      | libjpeg(-turbo)                              |
| QueryPerformanceCounter | SDL_GetTicks                                 |

## Build (Debian/Ubuntu)

    sudo apt install build-essential cmake pkg-config libsdl3-dev \
        libgl-dev libglu1-mesa-dev libjpeg-dev libmpg123-dev
    cmake -S . -B build
    cmake --build build -j

The `eskimo` binary is placed in the source directory, next to `data/`,
`levels/`, `maps/` and `soundfx/`. At startup the game changes to the folder
that holds the executable, so you can launch it from any directory.

## Run

    ./eskimo                 # 800x600 window, "good" detail
    ./eskimo -f              # fullscreen
    ./eskimo -r 5 -d 0       # 1024x768, excellent detail
    ./eskimo --help

Configure with `-DESKIMO_DEBUG_OUTPUT=ON` to print the game's debug
messages (for example missing files) to stderr.

## Notes

* The data files refer to their own files with Windows paths in mixed case
  (`data/bait.ase`, `maps\vapa.jpg`). `Platform.cpp` resolves those paths
  case-insensitively, so the data files can stay unchanged.
* `config.dat` (the highest unlocked stage) uses the same format as the
  Windows version.
* `maps/kylpyamme_logo_small.tga` is missing from the original release too, so
  the menu shows no logo.
