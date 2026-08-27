<div align="center">

# 2D Monsoon Flood Rescue & Evacuation Simulator

### Navigate the flood. Rescue the stranded. Reach safety before time runs out.

An interactive, Bangladesh-inspired rescue simulation built with **C++**, **legacy OpenGL**, and **FreeGLUT** for a Computer Graphics Lab project.

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![OpenGL](https://img.shields.io/badge/OpenGL-Legacy-5586A4?style=flat-square&logo=opengl&logoColor=white)
![FreeGLUT](https://img.shields.io/badge/Toolkit-FreeGLUT-2E8B57?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-4B5563?style=flat-square)
![Project](https://img.shields.io/badge/Project-Individual-B45309?style=flat-square)

## Gameplay Preview

![Gameplay Preview](docs/demoVdo.gif)

> ⏳ The GIF above is a bit large, so it may take a few seconds to fully load — please wait a moment or click on it once it appears.

🎬 You can also **[watch the full demo on YouTube](https://youtu.be/fn2_Uur6x3o)**.



</div>

---

## Screenshots

<table>
  <tr>
    <td align="center" width="50%">
      <img src="docs/screenshots/day_resucue_mode.png" alt="Day rescue mode" width="100%"/>
      <br/>
      <sub><b>Day rescue mode</b> — clear skies, storm clouds gathering over the flooded village</sub>
    </td>
    <td align="center" width="50%">
      <img src="docs/screenshots/night_rescue_mode.png" alt="Night rescue mode" width="100%"/>
      <br/>
      <sub><b>Night rescue mode</b> — starlit sky and moonlight change the mood of the mission</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <img src="docs/screenshots/Raining.png" alt="Heavy rain enabled" width="100%"/>
      <br/>
      <sub><b>Heavy rain enabled</b> — lightning, rising water, and intensified rainfall raise the difficulty</sub>
    </td>
    <td align="center" width="50%">
      <img src="docs/screenshots/Survivor_picked.png" alt="Survivor picked up" width="100%"/>
      <br/>
      <sub><b>Survivor picked up</b> — the boat carries two rescued villagers back toward the shelter</sub>
    </td>
  </tr>
  <tr>
    <td align="center" colspan="2">
      <img src="docs/screenshots/survivor_delivered_to_shelter.png" alt="Villagers delivered to shelter" width="60%"/>
      <br/>
      <sub><b>Villagers delivered safely</b> — passengers unloaded at the raised flood shelter, score updated</sub>
    </td>
  </tr>
</table>

---

## Project at a glance

| Item | Details |
|---|---|
| **Project type** | Interactive 2D flood rescue simulator |
| **Theme** | Monsoon flooding and emergency evacuation in Bangladesh |
| **Language** | C++17 |
| **Graphics** | Legacy OpenGL with FreeGLUT |
| **Round duration** | 60 seconds |
| **Rescue capacity** | Maximum 2 passengers per boat trip |
| **Group Members** | Mohammad Moinul Islam — ID: 233016212 |
| | Assad Ali Chowdhury — ID: 233009912 |
| **Department** | Computer Science and Engineering, East Delta University |

## The idea

Heavy monsoon rain has flooded a rural community. Several villagers are stranded beside partially submerged houses, while a raised flood shelter stands on safer ground. The player controls a rescue boat and must collect every survivor and transport them to the shelter before the countdown reaches zero or the rising water reaches someone who is still waiting.

This is more than a moving landscape. It combines a continuously animated environment with player input, rescue rules, proximity detection, passenger capacity, a rising hazard, scoring, and multiple game states. The result is a small but complete simulation in which the graphics and gameplay logic work together.

## Gameplay loop

```text
Start the mission
       ↓
Navigate toward a stranded villager
       ↓
Press E when the boat is close enough
       ↓
Carry up to two passengers
       ↓
Reach the raised shelter and press E
       ↓
Repeat until everyone is safe
```

### Mission rules

1. Start the simulation with `Enter`, `S`, or the on-screen **Start** button.
2. Move the boat toward a villager marked **HELP!**.
3. Press `E` within pickup range to bring the villager aboard.
4. The boat can carry no more than two passengers at once.
5. Return to the raised flood shelter and press `E` to unload safely.
6. Rescue all five villagers before the 60-second timer expires.
7. The mission fails if time runs out or the rising floodwater reaches a waiting survivor.

## What makes the scene feel alive

- Heavy animated rainfall, moving storm clouds, lightning flashes, and a changing sky
- Layered floodwater with waves, floating debris, and boat splashes
- Boat movement with bobbing, direction-based tilt, translation, rotation, and scaling
- Animated villagers, passengers, environmental objects, and shelter warning light
- Day/night mode and a rain toggle for visible environmental changes
- Adjustable flood speed that directly changes the difficulty
- A raised shelter designed to remain visually safe as the water level increases
- Responsive letterboxed viewport that preserves the scene's original aspect ratio

## Controls

| Input | Action |
|---|---|
| `Enter` or `S` | Start the mission |
| `←` / `→` | Move the rescue boat left or right |
| `↑` / `↓` | Make a small forward/backward adjustment |
| `E` | Pick up a nearby survivor or unload passengers at the shelter |
| `P` | Pause or resume the simulation |
| `R` | Toggle rain during play; restart after the mission ends |
| `N` | Toggle day/night mode |
| `+` / `-` | Increase or decrease flood speed |
| `H` | Show or hide the help panel |
| `Esc` | Return to the menu; press again from the menu to exit |
| Mouse | Use the on-screen Start, Pause, Rain, Reset, and Help buttons |

## Computer graphics concepts demonstrated

| Concept | Application in the project |
|---|---|
| **OpenGL primitives** | Houses, shelter, boat, people, trees, clouds, mountains, water, and HUD |
| **Translation** | Boat navigation, cloud movement, debris, rainfall, and local object placement |
| **Rotation** | The rescue boat tilts naturally while changing direction |
| **Scaling** | Boat animation, passengers, clouds, and reusable scene elements |
| **Double buffering** | `GLUT_DOUBLE` prevents visible flicker during animation |
| **Timer animation** | `glutTimerFunc` updates the scene at approximately 60 frames per second |
| **Keyboard input** | Normal keys control actions and special keys control movement |
| **Mouse input** | Clickable controls make the simulation easier to demonstrate |
| **Proximity detection** | A survivor can only be collected when the boat is within range |
| **Alpha blending** | Used for rain, water layers, messages, lightning, and overlays |
| **Viewport handling** | Resizing preserves the intended scene proportions |

<details>
<summary><strong>How the program works internally</strong></summary>

The application begins by creating a double-buffered GLUT window and registering its callback functions. GLUT then runs the event loop and calls the appropriate function whenever the scene must be drawn, a key or mouse button is used, the window is resized, or the animation timer fires.

```text
Program startup
   └── Initialize GLUT and OpenGL state
       └── Register display, timer, keyboard, special-key,
           mouse, and reshape callbacks
           └── Enter the GLUT event loop
               ├── Render the current scene
               ├── Update animation and countdown
               ├── Process player input
               └── Evaluate pickup, shelter, win, and lose conditions
```

The main game state stores the boat position, passenger count, survivor status, remaining time, water level, weather mode, flood speed, pause state, and mission result. Each timer update advances animation values and game rules, then requests a new frame. The display callback reads that state and redraws the complete scene from OpenGL primitives.

</details>

## Build and run on Windows

The recommended beginner setup is **MSYS2 UCRT64**. Complete the installation once; after that, the project can be rebuilt and launched with one short command.

### 1. Install MSYS2

Download MSYS2 from [msys2.org](https://www.msys2.org/), install it in the default location, and open **MSYS2 UCRT64** from the Windows Start menu. Do not use the plain MSYS terminal or an unrelated MinGW terminal.

### 2. Update the package database

```bash
pacman -Syu
```

If MSYS2 asks to close the terminal, reopen **MSYS2 UCRT64** and run the same command again.

### 3. Install the compiler and FreeGLUT

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-freeglut git
```

Press `Enter` to accept the default package selection and type `Y` when asked to continue.

### 4. Open the project directory

```bash
cd "/d/East DeltA/Graphics Course Lab/Monsoon-Flood-Rescue-GLUT"
```

Alternatively, type `cd `, drag the project folder into the UCRT64 terminal, and press `Enter`.

### 5. Use the one-command shortcut

```bash
./run
```

The shortcut compiles the latest `src/main.cpp` and launches the game only if compilation succeeds. Close the currently running game window before rebuilding after a code change.

<details>
<summary><strong>Manual Windows build command</strong></summary>

```bash
mkdir -p build
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp \
  -o build/MonsoonFloodRescue.exe \
  -lfreeglut -lopengl32 -lglu32
./build/MonsoonFloodRescue.exe
```

The included build script performs the same task:

```bash
bash build-windows.sh
./build/MonsoonFloodRescue.exe
```

</details>

<details>
<summary><strong>Linux build instructions</strong></summary>

On Ubuntu or Debian:

```bash
sudo apt update
sudo apt install build-essential freeglut3-dev
bash build-linux.sh
./build/MonsoonFloodRescue
```

</details>

<details>
<summary><strong>CMake alternative</strong></summary>

After installing a C++ compiler, CMake, OpenGL, and FreeGLUT:

```bash
cmake -S . -B build
cmake --build build
```

Run `MonsoonFloodRescue` or `MonsoonFloodRescue.exe` from the `build` directory.

</details>

## Project structure

```text
Monsoon-Flood-Rescue-GLUT/
├── src/
│   └── main.cpp              # Rendering, input, animation, and game logic
├── docs/
│   ├── demoVdo.gif                           # Auto-playing gameplay preview (used in this README)
│   ├── demoVdo.mp4                           # Full-quality gameplay demonstration video
│   └── screenshots/
│       ├── day_resucue_mode.png              # Day rescue mode
│       ├── night_rescue_mode.png             # Night rescue mode
│       ├── Raining.png                       # Heavy rain enabled
│       ├── Survivor_picked.png               # Survivor picked up
│       └── survivor_delivered_to_shelter.png # Villagers delivered to shelter
├── CMakeLists.txt            # Cross-platform CMake configuration
├── build-windows.sh          # Windows/MSYS2 build script
├── build-windows.bat         # Windows batch build script
├── build-linux.sh            # Linux build script
├── run                       # One-command build-and-run shortcut
├── BEGINNER_GUIDE_BN.md      # Beginner-friendly Bangla guide
├── PROJECT_PROPOSAL.txt      # Submitted project concept
├── LICENSE                   # MIT License
└── README.md                 # Project documentation
```

## Demonstration checklist

For a short lab presentation, the following sequence shows the main features clearly:

1. Start the mission and show the moving rain, clouds, water, and boat animation.
2. Move near a survivor and press `E` to demonstrate proximity-based pickup.
3. Pick up a second person to show the two-passenger capacity.
4. Travel to the raised shelter and unload both passengers.
5. Toggle rain with `R` and day/night mode with `N`.
6. Change flood speed using `+` and `-`, then pause and resume with `P`.
7. Resize the window to demonstrate the responsive viewport.

## Troubleshooting

<details>
<summary><strong><code>g++: command not found</code></strong></summary>

Open **MSYS2 UCRT64**, not Git Bash or the plain MSYS terminal, and install the UCRT64 compiler package:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc
```

</details>

<details>
<summary><strong><code>GL/freeglut.h: No such file or directory</code></strong></summary>

Install FreeGLUT from the same UCRT64 terminal:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-freeglut
```

</details>

<details>
<summary><strong>VS Code shows a red underline under <code>freeglut.h</code>, but the game builds</strong></summary>

The compiler is working; only VS Code IntelliSense is using the wrong include path or compiler. In the C/C++ extension settings, select this compiler:

```text
C:\msys64\ucrt64\bin\g++.exe
```

Then reload VS Code.

</details>

<details>
<summary><strong>The executable opens and closes immediately</strong></summary>

Launch it from the UCRT64 terminal so any error remains visible:

```bash
./build/MonsoonFloodRescue.exe
```

</details>

## Design scope and originality

This is an individual Computer Graphics Lab project developed around a locally meaningful flood-rescue scenario. The project does not rely on external gameplay images at runtime: the visual scene is constructed from OpenGL primitives, transformations, colors, transparency, and animation. The combination of limited boat capacity, survivor pickup range, rising floodwater, a raised shelter, weather control, and timed evacuation gives the simulation its own gameplay identity.

## Author

**Mohammad Moinul Islam**  
Student ID: **233016212**  
Department of Computer Science and Engineering  
East Delta University

## License

This project is released under the [MIT License](LICENSE).

---

<div align="center">

**Built as an individual Computer Graphics Lab project — one boat, five lives, sixty seconds.**

</div>
