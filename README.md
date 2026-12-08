# MickyMouseClubHouse

This C++17 setup vendors GLFW 3.5.1, GLM, GLAD, miniaudio, stb_image, and stb_truetype in `external/`.

Configure with CMake 3.16 or later and a C++ compiler.

```sh
cmake -S . -B build
```

Add either `main.cpp` or `main.c++` at the repository root to create the
`MickyMouseClubHouse` target. CMake picks up other `.cpp` and `.c++` files
in the root as well.

```sh
cmake --build build --target MickyMouseClubHouse
```

The `.gitignore` ignores most of `external/`. Use `git add -f external/`
when committing the full dependency setup.
