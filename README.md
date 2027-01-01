# Peppermint
This is a simple 2d platformer programmed for the hackclub Mipmap event. It was made with SDL3, GLM, OpenGL, and Glaze for JSON loading.

## Running
Download the release corresponding to your operating system from the [Releases](https://github.com/barchitect2025/mipmapproject/releases). Then extract the downloaded zip or tarball and double click the executable, mipper or mipper.exe on windows.

## Compiling

### Prerequisites
- CMake
- Clang

### 1. Clone the repository
```bash
git clone --recursive https://github.com/barchitect2025/mipmapproject
cd mipmapproject
```

If you didn't use the --recursive flag, no worries, run this:
```bash
git submodule update --init --recursive
```

### 2. Compile
```bash
# Linux
cmake --preset linux-release
cmake --build --preset linux-release

# Windows
cmake --preset native-windows-release
cmake --build --preset native-windows-release

# NOTE: Native windows release is compiling from windows to windows, windows release is cross compiling from linux to windows.
```

### 3. Run
```bash
# Linux
./build/linux-release/bin/mipper

# Windows
.\build\native-windows-release\bin\mipper.exe
```

## License
* **Code:** Licensed under the [MIT License](LICENSE)
* **Original Assets:** All original artwork, audio, and media files in `/resources` are **All Rights Reserved** (see [ASSETS_LICENSE.txt](ASSETS_LICENSE.txt)).
* **Third-Party Assets:** The font `Pixel12x10` is created by `Corne2Plum3` and is licensed under `SIL Open Font License 1.1`. See [THIRD_PARTY_LICENSES.txt](THIRD_PARTY_LICENSES.txt) for full third-party license texts.
