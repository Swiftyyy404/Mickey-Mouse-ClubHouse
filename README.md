<div align="center">

# Mickey Mouse ClubHouse

**A cozy little house. Please don't press Q.**

An interactive 3D scene written from scratch in C++17 and OpenGL 3.3. No game engine.

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![OpenGL 3.3](https://img.shields.io/badge/OpenGL-3.3_core-5586A4?logo=opengl&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.22+-064F8C?logo=cmake&logoColor=white)

<table>
  <tr>
    <th>Before Q</th>
    <th>After Q</th>
  </tr>
  <tr>
    <td><img src="docs/cozy.png" alt="The kitchen in warm, normal lighting" width="420"></td>
    <td><img src="docs/horror.gif" alt="The same kitchen in horror mode, with red flickering light, a swaying camera, and doors opening by themselves" width="420"></td>
  </tr>
</table>

[Run it](#run-it) · [Controls](#controls) · [How it works](#how-it-works) · [Team](#team)

</div>

## What is this?

You wake up in a bedroom. You can hear rain outside. There's a book on the desk, a fan in the corner, and a kitchen next door. Walk around, open the fridge, read the book.

Then press <kbd>Q</kbd>. The lights turn red and start to flicker, the ceiling light swings, the camera sways, and everything that can move starts moving by itself at 40% speed.

> **Heads up:** horror mode has flickering lights and camera shake.

## Look around

<table>
  <tr>
    <td><img src="docs/interact.gif" alt="The camera gliding to the fridge as its door opens" width="420"></td>
    <td><img src="docs/kitchen.png" alt="Third-person view of the player in the kitchen, with the controls panel" width="420"></td>
  </tr>
  <tr>
    <td><b>Interact.</b> The camera glides in, the object plays its animation, and the camera returns to you.</td>
    <td><b>Explore.</b> Walk through two furnished rooms in first or third person.</td>
  </tr>
  <tr>
    <td><img src="docs/top.png" alt="Orthographic top view of the bedroom" width="420"></td>
    <td><img src="docs/front.png" alt="Orthographic front view of the kitchen" width="420"></td>
  </tr>
  <tr>
    <td><b>Top view.</b> The room as a floor plan.</td>
    <td><b>Front view.</b> The nearest wall is clipped away, like a dollhouse.</td>
  </tr>
</table>

Eight objects respond to <kbd>E</kbd>:

| Kitchen | Bedroom |
| --- | --- |
| Fridge, oven, cabinet, trash can | Book, fan, curtains, folding phone |

## Run it

You need Git, [CMake](https://cmake.org/download/) 3.22 or newer, [Ninja](https://ninja-build.org/), and a 64-bit C++17 compiler. These steps were tested on Windows with MinGW-w64 GCC 14.2.

**1. Clone the project**

```powershell
git clone https://github.com/Swiftyyy404/Mickey-Mouse-ClubHouse.git
cd Mickey-Mouse-ClubHouse
```

**2. Get the libraries** (first time only, since they aren't stored in this repo)

```powershell
git clone --depth 1 -b 3.5.1 https://github.com/glfw/glfw.git external/glfw-3.5.1
git clone --depth 1 -b 1.0.3 https://github.com/g-truc/glm.git external/glm
git clone --depth 1 -b v6.0.5 https://github.com/assimp/assimp.git external/assimp
git clone --depth 1 -b v1.92.8 https://github.com/ocornut/imgui.git external/imgui

# glad and stb_image already come with GLFW and Assimp, so just copy them into place
mkdir external/glad/include/glad
copy external/glfw-3.5.1/deps/glad/gl.h external/glad/include/glad/
copy external/assimp/contrib/stb/stb_image.h external/third_party/
```

**3. Configure the build**

```powershell
cmake -S . -B build -G Ninja
```

**4. Compile** (the first build takes a while because it includes Assimp)

```powershell
cmake --build build --target MickyMouseClubHouse --parallel 4
```

**5. Run**

```powershell
.\build\MickyMouseClubHouse.exe
```

Run it from the project folder so it can find the models, shaders and sounds.

> **Configure step failing?** Check the compiler CMake prints at the start. If it found an old or 32-bit GCC, put your 64-bit MinGW `bin` folder first in your `PATH`, delete the `build` folder, and configure again.

## Controls

| Key | Action |
| --- | --- |
| <kbd>W</kbd> <kbd>A</kbd> <kbd>S</kbd> <kbd>D</kbd> | Walk |
| Arrow keys, or drag with the right mouse button | Look around |
| <kbd>E</kbd> | Interact with the object in front of you, or leave an interaction early |
| <kbd>R</kbd> | Switch rooms |
| <kbd>1</kbd> <kbd>2</kbd> <kbd>3</kbd> | Top, front and side views |
| <kbd>4</kbd> | Switch between first and third person |
| <kbd>Q</kbd> | You were warned |
| <kbd>Esc</kbd> | Quit |

## How it works

The project is about 3,300 lines of our own C++ and GLSL. These are the parts we'd point you to first.

**Three kinds of animation, one interface.** The models are animated in different ways: doors move whole nodes, the phone bends a skeleton, and the curtains morph between shapes. [`AnimatedModel`](render/AnimatedModel.cpp) and [`Animator`](render/utils/Animator.cpp) support all three, with interpolated keyframes and up to four bone influences per vertex, blended in the [vertex shader](render/shaders/AnimatedVertexShader.glsl).

**A camera that glides from any view.** Pressing <kbd>E</kbd> works from all five camera modes. The camera takes the shorter way round to face the object, and its distance depends on the object's size. From the flat overview modes, it also blends from orthographic to perspective projection on the way in. See [`InteractionThingy.h`](InteractionThingy.h) and [`Renderer.cpp`](render/Renderer.cpp).

**Lighting that sets the mood.** The [fragment shader](render/shaders/FragSheder.glsl) uses Blinn-Phong shading with a directional light, a pulsing ceiling light, and a spotlight over the kitchen table or under the bedroom lamp. Horror mode reuses the same shader and lights, and only changes their color, brightness and position.

**Walls without textures.** The wall panels, seams, rails and grain are all calculated in the fragment shader.

**Collisions that slide.** Movement is checked separately on each axis, so you slide along furniture instead of sticking to it. See [`Transition.h`](Transition.h).

**Models that fit the room.** Downloaded models come in every size and origin. Each one is measured on load, then scaled and placed to match the dimensions in [`CONSTANTS.h`](CONSTANTS.h).

### Each frame

```mermaid
flowchart LR
    A[Read input] --> B[Pick camera and<br/>projection]
    B --> C[Set lights<br/>cozy or horror]
    C --> D[Draw room, player<br/>and furniture]
    D --> E[Advance and draw<br/>animated objects]
    E --> F[Move player and<br/>check collisions]
    F --> G[Draw controls panel]
    G --> A
```

### Where things are

```text
main.cpp               Window setup and main loop
Transition.h           Input, movement and collisions
InteractionThingy.h    Interaction camera
Hud.h                  On-screen controls panel
State.h, CONSTANTS.h   Shared state, room layout and tuning values
render/                Models, animation, rooms and player
render/shaders/        GLSL shaders
state/                 Sound effects and background audio
models/, sounds/       Assets
```

**Built with** [GLFW](https://github.com/glfw/glfw), [glad](https://github.com/Dav1dde/glad), [GLM](https://github.com/g-truc/glm), [Assimp](https://github.com/assimp/assimp), [Dear ImGui](https://github.com/ocornut/imgui), [stb_image](https://github.com/nothings/stb) and [miniaudio](https://github.com/mackron/miniaudio).

## Team

Made by [@Swiftyyy404](https://github.com/Swiftyyy404), [@wissaaamm](https://github.com/wissaaamm), [@joudyyasser](https://github.com/joudyyasser) and [@janaSalehs](https://github.com/janaSalehs).

## Model credits

These models are from Sketchfab:

| Model | Author | License |
| --- | --- | --- |
| [Book animated book, historical book](https://sketchfab.com/3d-models/book-animated-book-historical-book-097f8683aa5d4c9da1530d6119c20ac3) | [khalidrahmanhanify](https://sketchfab.com/khalidrahmanhanify) | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| [Animated display Cabinet](https://sketchfab.com/3d-models/animated-display-cabinet-938a9ba5180142818dfb0f50fe41f95c) | [anfang](https://sketchfab.com/A_void) | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| [Fridge](https://sketchfab.com/3d-models/fridge-c383302237e140668e0a52a9df1a10de) | [lagesnpiet](https://sketchfab.com/lagesnpiet) | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| [Stove](https://sketchfab.com/3d-models/stove-a9b2ef77bcbb4901aa433d16ec099b1c) (our oven) | [spooneystone](https://sketchfab.com/spooneystone) | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| [Pedestal Fan](https://sketchfab.com/3d-models/pedestal-fan-fbde233657574586aa5e8fe83b2f4675) | [Ahmed Emara](https://sketchfab.com/emara666) | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| [Trash Can with animations](https://sketchfab.com/3d-models/trash-can-with-animations-garbage-can-animated-d4bed4900def46e7b2f098b0a9ec6209) | [AmongModels](https://sketchfab.com/amongmodels) | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| [Apple iPhone Duo Fold Star White 2026](https://sketchfab.com/3d-models/apple-iphone-duo-fold-star-white-2026-animated-240492141edd4594ae13082a7fcbbb29) | [extraakash](https://sketchfab.com/AakashMansukhani) | [Sketchfab Standard](https://sketchfab.com/licenses) |

<sub>Not affiliated with or endorsed by Disney.</sub>
