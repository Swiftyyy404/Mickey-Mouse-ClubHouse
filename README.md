# MickyMouseClubHouse

Configure the build:
```powershell
cmake -S . -B build -G Ninja
```

Compile:
```powershell
cmake --build build --target MickyMouseClubHouse
```

Run:
```powershell
.\build\MickyMouseClubHouse.exe
```

The build requires the `stb_image.h` header. CMake searches standard include paths and an `stb` subdirectory; on MSYS2 UCRT64, install it with:

```powershell
& C:\msys64\usr\bin\pacman.exe -S mingw-w64-ucrt-x86_64-stb
```


Project distribution: (Deadline thursday 8:30 pm)
Kitchen Models (8 models, of which 4 are interactive -- do the interaction animations, the jump scare): Mohamed Wissam

Bedroom Models (8 models, of which 4 are interactive -- do the interaction animations): Jana

Player (keys he can use, different view types and prespectives, player model): Mohamed Alaa

Rooms (just the empty rooms, the going between rooms, 3 sources total lighting): Judy

Still yet to be done:
1-Horror effect
2-sounds (bonus)
3-video