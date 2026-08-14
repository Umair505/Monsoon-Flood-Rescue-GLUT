# 2D Monsoon Flood Rescue & Evacuation Simulator

An interactive Bangladesh-inspired flood rescue simulation created in C++ with legacy OpenGL and FreeGLUT for a Computer Graphics Lab group project.

The player operates an animated rescue boat, picks up stranded villagers from flooded houses, and carries them to the flood shelter before the water reaches a survivor or the 120-second countdown ends. The boat can carry two people at a time.



![Gameplay preview](docs/preview.png)

> The preview is a representative capture of the rendered gameplay scene. Visual details can vary slightly with the operating system and OpenGL driver.

## Why this project has substantial complexity

- Real-time timer-based animation for waves, rain, clouds, lightning, people, and boat bobbing
- Keyboard and mouse interaction
- Translation, rotation, and scaling transformations on the rescue boat and scene objects
- Proximity/collision detection for picking up survivors
- Boat capacity, scoring, countdown, rising water, and win/lose states
- Dynamic day/night mode, weather toggle, and adjustable flood speed
- Responsive viewport that keeps the original aspect ratio when the window is resized
- All visuals are drawn from OpenGL primitives; no external image assets are required at runtime

## Controls

| Key/action | Function |
|---|---|
| `Enter` or `S` | Start the simulation |
| `Left Arrow` / `Right Arrow` | Move the rescue boat |
| `Up Arrow` / `Down Arrow` | Small forward/backward movement |
| `E` | Pick up a nearby survivor or unload passengers at the shelter |
| `P` | Pause/resume |
| `R` | Toggle rain while playing; restart after game over |
| `N` | Toggle day/night mode |
| `+` / `-` | Increase/decrease flood speed |
| `H` | Show/hide help panel |
| `Esc` | Return to menu; from menu, exit |
| Mouse | Click the Start, Pause, Rain, Reset, or Help buttons |

## Windows setup (recommended for beginners)

The recommended environment is **MSYS2 UCRT64**. MSYS2 currently recommends UCRT64 for users who are unsure which environment to choose.

### 1. Install MSYS2

1. Download MSYS2 from <https://www.msys2.org/>.
2. Run the installer and keep the default installation folder.
3. Open **MSYS2 UCRT64** from the Windows Start menu. Do not open the plain `MSYS2 MSYS` terminal.

### 2. Update MSYS2

Run:

```bash
pacman -Syu
```

If the terminal asks you to close it, close it, open **MSYS2 UCRT64** again, and run the same command once more.

### 3. Install the compiler and FreeGLUT

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-freeglut git
```

Press `Enter` to accept the default choices, then type `Y` when asked to continue.

### 4. Open the project folder

If the unzipped project is in your Windows Downloads folder, run a command like this, replacing `YourWindowsName` with your Windows user name:

```bash
cd /c/Users/YourWindowsName/Downloads/Monsoon-Flood-Rescue-GLUT
```

Tip: type `cd ` (including the space), drag the project folder into the terminal window, and press `Enter`.

### 5. Build

```bash
bash build-windows.sh
```

The executable will be created at `build/MonsoonFloodRescue.exe`.

### 6. Run

```bash
./build/MonsoonFloodRescue.exe
```

## Quick manual build command (Windows UCRT64)

```bash
mkdir -p build
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o build/MonsoonFloodRescue.exe -lfreeglut -lopengl32 -lglu32
./build/MonsoonFloodRescue.exe
```


## Build with CMake (cross-platform alternative)

After installing a C++ compiler, CMake, OpenGL, and FreeGLUT:

```bash
cmake -S . -B build
cmake --build build
```

Run the generated `MonsoonFloodRescue` or `MonsoonFloodRescue.exe` file inside the `build` folder.

## Gameplay objective

1. Start the game.
2. Move the boat horizontally toward a person marked `HELP!`.
3. When the boat is close, press `E` to pick up the person.
4. The boat holds a maximum of two passengers.
5. Move to the flood shelter on the far right and press `E` to unload.
6. Rescue all five villagers before the timer ends or rising water reaches anyone.

## Technical implementation

| Graphics concept | Where it appears |
|---|---|
| OpenGL primitives | Houses, shelter, boat, people, trees, clouds, mountains, water, HUD |
| Translation | Moving clouds, boat placement, people drawn in local coordinates |
| Rotation | Boat tilts while changing direction |
| Scaling | Boat animation pulse, passenger scale, reusable cloud sizes |
| Double buffering | Smooth animation using `GLUT_DOUBLE` |
| Timer callback | Approximately 60 updates per second with `glutTimerFunc` |
| Keyboard callbacks | Normal keys and GLUT special arrow keys |
| Mouse callback | Clickable on-screen controls |
| Collision/proximity | Survivor pickup when the boat is within a fixed horizontal distance |
| Blending | Transparent water, rain, message panel, and overlays |

## Project structure

```text
Monsoon-Flood-Rescue-GLUT/
├── src/
│   └── main.cpp
├── docs/
│   ├── preview.png
│   └── preview.svg
├── CMakeLists.txt
├── build-windows.sh
├── build-windows.bat
├── build-linux.sh
├── BEGINNER_GUIDE_BN.md
├── PROJECT_PROPOSAL.txt
├── LICENSE
└── README.md
```

## Troubleshooting

### `g++: command not found`

You opened the wrong terminal or did not install the compiler. Open **MSYS2 UCRT64** and repeat the package installation command.

### `freeglut.h: No such file or directory`

Install FreeGLUT in the UCRT64 terminal:

```bash
pacman -S mingw-w64-ucrt-x86_64-freeglut
```

### `cannot find -lfreeglut`

Make sure you are using **MSYS2 UCRT64**, not Command Prompt or the plain MSYS terminal, and reinstall the UCRT64 FreeGLUT package.

### The executable opens and immediately closes

Run it from the UCRT64 terminal so that any error remains visible:

```bash
./build/MonsoonFloodRescue.exe
```

## GitHub submission checklist

- [ ] Add group member names and IDs to the repository description or a Contributors section.
- [ ] Build and run the project on at least one Windows computer.
- [ ] Replace/add `docs/preview.png` with an actual screenshot from that computer if desired.
- [ ] Confirm that `README.md` displays correctly on GitHub.
- [ ] Submit the public GitHub repository link before the deadline.

## Academic note

Each member should understand the rendering functions, callbacks, transformation code, rescue logic, and build steps and be ready to explain them during a demonstration or viva.

## License

MIT License. See [LICENSE](LICENSE).
