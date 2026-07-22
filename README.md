<div align="center">
  
  <h1><strong>🌌 &nbsp; C O S M O S I M &nbsp; 3 D &nbsp; 🌌</strong></h1>
  
  <h2><strong>An Immersive & Interactive 3D Solar System Simulation</strong></h2>
  
  <br>

  [![Language](https://img.shields.io/badge/Language-C11-00599C.svg?style=for-the-badge&logo=c)](https://en.wikipedia.org/wiki/C11_(C_standard_revision))
  [![Graphics](https://img.shields.io/badge/Graphics-OpenGL%20%7C%20GLU-5586A4.svg?style=for-the-badge&logo=opengl)](https://www.opengl.org/)
  [![Windowing](https://img.shields.io/badge/Windowing-FreeGLUT-F29D00.svg?style=for-the-badge)](http://freeglut.sourceforge.net/)
  [![Platform](https://img.shields.io/badge/Platform-Windows%20(MSYS2)-4D4D4D.svg?style=for-the-badge&logo=windows)](https://www.msys2.org/)
  
  <br>
  
  *Explore the wonders of our solar system rendered in pure C using classical graphics techniques.*

</div>

<hr>

## 🔭 About the Project

**CosmoSim3D** is a fully interactive, real-time 3D simulation of our solar system. Built entirely in **C** using **OpenGL** and **FreeGLUT**, it demonstrates fundamental computer graphics concepts. It follows the classic callback-based structure often taught in university computer graphics coursework, making it both an educational tool and a visually stunning piece of software.

---

## 🧩 Core Components & Features

The simulation isn't just a static view; it's a dynamic, breathing model of the cosmos. Here is what you'll find:

### 🌟 The Central Star
*   **The Sun:** Features an animated pulsing glow, a white-hot core, an 8-layer corona, and rotating ray lines for a dramatic solar effect.

### 🪐 Planetary Bodies
*   **The 9 Planets:** Mercury, Venus, Earth, Mars, Jupiter, Saturn, Uranus, Neptune, and Pluto.
*   **Accurate Physics:** Calculated orbital velocities and axial tilts.
*   **Earth in Detail:** Features a custom per-vertex continent colour map (green land, blue oceans, brown deserts, white ice caps), dual rotating cloud layers, and a 3-layer translucent atmosphere.
*   **Atmospheres:** Translucent atmospheric halos on Venus, Earth, Mars, Uranus, and Neptune.
*   **Planetary Rings:** Detailed banded ring system for Saturn, and thin, subtle rings for Uranus.

### 🛰️ The Moon System
*   Explore our cosmic neighbors. Press `K` to toggle their orbit lines!

| Parent Planet | Moons | Characteristics |
| :--- | :--- | :--- |
| **Earth** | Moon | Grey-white, 8° orbital inclination |
| **Mars** | Phobos, Deimos | Small, fast, reddish-brown tones |
| **Jupiter** | Io, Europa, Ganymede | Ranging from yellowish-orange to grey. Ganymede takes the outer orbit. |
| **Saturn** | Titan | Distinctive warm sandy colour |
| **Neptune** | Triton | Icy blue-grey tone |

### ☄️ Cosmic Debris & Deep Space
*   **Comet:** A spectacular glowing comet complete with an animated blue trail.
*   **Asteroid Belt:** 520 dynamically generated rocky particles orbiting between Mars and Jupiter.
*   **Kuiper Belt:** 300 icy, blue-grey particles orbiting in the dark edges beyond Neptune.
*   **Star Field:** A volumetric deep-space background featuring 1,400 colored stars (blue-white, white, yellow, orange) distributed across 3 depth layers.

---

## ⚙️ How It Works (Technical Breakdown)

This project is a perfect showcase of the fixed-function OpenGL pipeline:

*   **3D Transformations & Projections:** Uses `glTranslatef()`, `glRotatef()`, and `gluPerspective()` to build the 3D space.
*   **Camera Mathematics:** Implements `gluLookAt()` with complex yaw, pitch, and distance calculations to provide **4 distinct camera modes** (Orbit, Follow, Top-down, Cinematic).
*   **Lighting & Materials:** Dynamic lighting using `GL_LIGHT0` anchored at the Sun. Each planet reacts to light based on custom `glMaterialfv()` properties.
*   **Alpha Blending & Depth:** Uses `GL_BLEND` for beautiful translucent effects (atmospheres, comet trails, rings) while ensuring correct occlusion with `GL_DEPTH_TEST`.
*   **Animation Loop:** Achieves a smooth ~60 FPS animation using a 16ms `glutTimerFunc()` callback.

---

## 🎮 Controls & Interaction

Dive in and take control of the simulation with your keyboard and mouse. 

> **💡 Pro Tip:** Press `H` to toggle the Heads-Up Display (HUD) and `F1` for the in-game help panel.

<details open>
<summary><b>🖱️ Camera & Mouse Controls</b></summary>
<br>

| Input | Action | Input | Action |
| :--- | :--- | :--- | :--- |
| **Left-Drag** | Rotate Camera | **Right-Drag** | Pan Camera Target |
| **Scroll Wheel** | Zoom In / Out | `W`, `A`, `S`, `D` | Move Camera Target |
| `C` | Cycle Camera Mode | `Q` / `E` | Move Target Up / Down |
| `F` | Follow Selected Body | `T` / `V` | Top-Down / Orbit View |

</details>

<details open>
<summary><b>🔢 Planet Selection</b></summary>
<br>

| Key | Body | Key | Body |
| :--- | :--- | :--- | :--- |
| `0` | Sun | `5` | Jupiter |
| `1` | Mercury | `6` | Saturn |
| `2` | Venus | `7` | Uranus |
| `3` | Earth | `8` | Neptune |
| `4` | Mars | `9` / `P` | Pluto |
| `Left` / `Right`| Cycle all bodies | | |

</details>

<details open>
<summary><b>🎛️ Simulation Toggles</b></summary>
<br>

| Key | Action | Key | Action |
| :--- | :--- | :--- | :--- |
| `Space` | Pause / Resume | `G` | Reference Grid |
| `+` / `-` | Increase / Decrease Speed | `M` | Comet |
| `R` | Reset Scene | `H` / `F1` | HUD / Help Panel |
| `O` / `K` | Planet Orbits / Moon Orbits | `F11` | Fullscreen Toggle |
| `L` | Name Labels | `Esc` | Quit Simulation |
| `B` / `N` | Asteroid Belt / Atmospheres | `J` | Star Field |

</details>

---

## 🚀 Installation & Setup

> This guide is tailored for **Windows** using the **MSYS2 MinGW64** toolchain.

### 1. Prerequisites
Download and install [MSYS2](https://www.msys2.org). Once installed, open the **MSYS2 MinGW64** terminal and install the required GCC compiler and FreeGLUT libraries:
```bash
pacman -S --needed mingw-w64-x86_64-gcc mingw-w64-x86_64-freeglut
```

### 2. Get the Code & Compile
Clone the repository and navigate to the project directory in your terminal to compile the C code:
```bash
git clone https://github.com/your-username/CosmoSim3D.git
cd CosmoSim3D
gcc main.c -o CosmoSim3D.exe -std=c11 -O2 -Wall -Wextra -lfreeglut -lopengl32 -lglu32 -lm
```

### 3. Execution
Launch the simulation!
```bash
./CosmoSim3D.exe
```

---

## 📸 Screenshots

*(Add screenshots of your project here by replacing this placeholder text. For example:)*
<p align="center">
  <img src="https://via.placeholder.com/800x450.png?text=CosmoSim3D+Screenshot" alt="CosmoSim3D Simulation View" style="border-radius: 10px;">
</p>

---

## 🤝 Contributing

Contributions, issues, and feature requests are immensely welcome!
Feel free to check the [issues page](../../issues).

1. **Fork** the Project
2. **Create** your Feature Branch (`git checkout -b feature/AmazingFeature`)
3. **Commit** your Changes (`git commit -m 'Add some AmazingFeature'`)
4. **Push** to the Branch (`git push origin feature/AmazingFeature`)
5. **Open** a Pull Request

---

## 📜 License

Distributed under the MIT License. See `LICENSE` for more information.

---
<div align="center">
  <i>Developed with ❤️ for computer graphics education.</i>
</div>
