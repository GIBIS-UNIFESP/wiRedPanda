# Building

## On Windows

Install Qt 6.12.1 with the [Qt online installer](https://www.qt.io/download), selecting under Qt 6.12.1 the MSVC 2022
64-bit build, which includes Qt SVG, and, under its Additional Libraries, Qt Multimedia and Qt Image Formats.

Then open CMakeLists.txt in Qt Creator and press Ctrl+R to build and run.

## On Linux & macOS

### Dependencies

Qt 6.8.0+ with the Multimedia and Svg modules, and CMake 3.27 or later, are needed for building. The recommended Qt is
6.12.1, the version CI tests and the releases bundle, installed with
[aqtinstall](https://github.com/miurahr/aqtinstall), which gives the same Qt whatever your OS release. On Linux it needs
glibc 2.34 or later, which Debian 12, Ubuntu 22.04 and later releases have. The recipes below install CMake 3.27 or
later into the same virtual environment, so the system's CMake does not need to be new enough.

* Debian and Ubuntu

```bash
sudo apt-get update
sudo apt-get install build-essential zlib1g-dev libgl1-mesa-dev libpulse-dev git python3 python3-pip python3-venv \
    libxcb-cursor0 libxcb-icccm4 libxcb-image0 libxcb-keysyms1 libxcb-render-util0 libxcb-shape0 libxkbcommon-x11-0 \
    libxrandr2 libwayland-cursor0 libwayland-egl1 libva2 libva-drm2 -y
python3 -m venv ~/venv
~/venv/bin/pip install "cmake>=3.27" "aqtinstall==3.*"
~/venv/bin/aqt install-qt linux desktop 6.12.1 -m qtmultimedia qtimageformats --outputdir ~/Qt
PATH=~/venv/bin:~/Qt/6.12.1/gcc_64/bin:$PATH
export PATH
```

`zlib1g-dev` is zlib's headers, with which wiRedPanda reads its files. `libva2` and `libva-drm2` are what Qt Multimedia
links: without them the build stops at its link. The `libxcb-*`, `libxkbcommon-x11-0`, `libxrandr2` and `libwayland-*`
packages are what Qt's X11 and Wayland platform plugins and its multimedia backend load at run time; a desktop install
usually has them already. On other distributions, install their equivalents with your package manager, then run the last
five lines.

* macOS (with the Xcode command line tools: `xcode-select --install`)

```bash
python3 -m venv ~/venv
~/venv/bin/pip install "cmake>=3.27" "aqtinstall==3.*"
~/venv/bin/aqt install-qt mac desktop 6.12.1 -m qtmultimedia qtimageformats --outputdir ~/Qt
PATH=~/venv/bin:~/Qt/6.12.1/macos/bin:$PATH
export PATH
```

* From your distribution's packages

If your distribution ships Qt 6.8 or later (Debian 13, Ubuntu 26.04, Fedora, Arch Linux), its packages work too.
Debian 12 and Ubuntu 22.04 and 24.04 ship an older Qt.

```bash
# Debian 13, Ubuntu 26.04
sudo apt install build-essential cmake ninja-build zlib1g-dev qt6-base-dev qt6-multimedia-dev qt6-svg-dev
# Fedora
sudo dnf install gcc-c++ cmake ninja-build zlib-ng-compat-devel qt6-qtbase-devel qt6-qtmultimedia-devel qt6-qtsvg-devel
# Arch Linux-based
sudo pacman -S base-devel cmake ninja qt6-base qt6-multimedia qt6-svg
# macOS, with Homebrew
brew install cmake ninja qt6
```

Qt Image Formats, which adds plugins for more image types (WebP, TIFF and others), is optional here; the aqtinstall
recipes above install it.

Qt can also be installed from the [Qt website](https://www.qt.io/download) or
[built from source](https://wiki.qt.io/Building_Qt_6_from_Git).

### Build process

**Requirements**: Install Ninja build system:

* Windows: `choco install ninja` or `scoop install ninja`
* Linux: `apt install ninja-build` or `yum install ninja-build`
* macOS: `brew install ninja`

**Build commands (all platforms):**

```bash
git clone https://github.com/GIBIS-UNIFESP/wiredpanda
cd wiredpanda
cmake --preset release
cmake --build --preset release
```

This process could take a while. Once concluded, the binary will be located at `wiredpanda/build-release/wiredpanda`, on Linux, and at `wiredpanda/build-release/wiredpanda.app/Contents/MacOS/wiredpanda` on macOS.

## Licensing

wiRedPanda is licensed under the [GNU General Public License, Version 3.0](http://www.gnu.org/licenses/).

See [`LICENSE`](LICENSE) for the full license text.

```text
Copyright (C) 2026 - Davi Morales, Fábio Cappabianco, Lucas Lellis, Rodrigo Torres and Vinícius Miguel.

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see http://www.gnu.org/licenses/.
```
