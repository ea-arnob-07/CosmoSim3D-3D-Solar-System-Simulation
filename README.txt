========================================================================
  CosmoSim3D: Interactive 3D Solar System Simulation
========================================================================

  Language  : C (C11)
  Graphics  : OpenGL (Fixed-Function Pipeline) + GLU
  Windowing : FreeGLUT
  Platform  : Windows (MSYS2 MinGW64)
  Build     : GCC MinGW64

  A fully interactive 3D solar system built in pure C using OpenGL,
  GLU, and FreeGLUT — following the classic callback-based structure
  taught in graphics coursework.

========================================================================
  FEATURES
========================================================================

  - Sun         : Animated pulsing glow, white-hot core, 8-layer corona,
                  rotating ray lines (solar corona effect)
  - Planets     : Mercury, Venus, Earth, Mars, Jupiter, Saturn, Uranus,
                  Neptune, Pluto — all with orbits and axial tilts
  - Earth       : Per-vertex continent colour map (green land, blue ocean,
                  brown deserts, white ice caps), dual rotating cloud
                  layers, 3-layer atmosphere
  - Moons       : Earth's Moon, Phobos, Deimos (Mars), Io, Europa,
                  Ganymede (Jupiter), Titan (Saturn), Triton (Neptune)
  - Rings       : Saturn's banded ring system, Uranus' thin rings
  - Atmospheres : Translucent halos for Venus, Earth, Mars, Uranus, Neptune
  - Comet       : Glowing comet with animated blue trail
  - Asteroid Belt: 520 rocky particles between Mars and Jupiter
  - Kuiper Belt : 300 icy blue-grey particles beyond Neptune
  - Star Field  : 1,400 colored stars (blue-white, white, yellow, orange)
                  in 3 size layers for depth
  - Camera      : 4 modes — Orbit, Follow, Top View, Cinematic
  - HUD         : Live FPS, speed, selected body, camera mode

========================================================================
  MOON SYSTEM
========================================================================

  Moon      Parent   Notes
  --------- -------- ------------------------------------------
  Moon      Earth    Grey-white, 8 degree inclination
  Phobos    Mars     Small and fast, reddish-brown
  Deimos    Mars     Smaller and slower
  Io        Jupiter  Yellowish, closest orbit
  Europa    Jupiter  Mid-orbit, slightly orange
  Ganymede  Jupiter  Largest moon, outer orbit
  Titan     Saturn   Warm sandy colour
  Triton    Neptune  Blue-grey tone

  Press K to toggle moon orbit path lines.

========================================================================
  PROJECT FILES
========================================================================

  main.c             - Complete C + OpenGL + FreeGLUT source (~1700 lines)
  CosmoSim3D.exe     - Compiled executable (MSYS2 MinGW64)
  README.txt         - This file
  PROJECT_FILES.txt  - Short file listing

========================================================================
  INSTALLATION / SETUP  (MSYS2 MinGW64 on Windows)
========================================================================

  Step 1 - Install MSYS2
    Download and install from https://www.msys2.org

  Step 2 - Install GCC and FreeGLUT
    Open the MSYS2 MinGW64 terminal and run:
      pacman -S --needed mingw-w64-x86_64-gcc mingw-w64-x86_64-freeglut

  Step 3 - (Optional) Add to Windows PATH
    C:\msys64\mingw64\bin

  Step 4 - Verify
    gcc --version
    ls /mingw64/lib | grep glut

========================================================================
  COMPILATION & EXECUTION
========================================================================

  Navigate to the project folder in your MSYS2 MinGW64 terminal:
    cd /d/3D_SOLAR_SYSTEM

  Compile:
    gcc main.c -o CosmoSim3D.exe -std=c11 -O2 -Wall -Wextra ^
        -lfreeglut -lopengl32 -lglu32 -lm

  Run:
    ./CosmoSim3D.exe

========================================================================
  CONTROLS
========================================================================

  MOUSE
  ---------------------------------------------------------------
  Left-Drag          Rotate camera
  Right-Drag         Pan camera target
  Scroll Wheel       Zoom in / out

  PLANET SELECTION
  ---------------------------------------------------------------
  0                  Sun
  1                  Mercury
  2                  Venus
  3                  Earth
  4                  Mars
  5                  Jupiter
  6                  Saturn
  7                  Uranus
  8                  Neptune
  9 / P              Pluto
  Left / Right       Cycle through all bodies

  CAMERA MODES
  ---------------------------------------------------------------
  C                  Cycle camera mode (Orbit > Follow > Top > Cinematic)
  F                  Follow the selected body
  T                  Top-down view
  V                  Return to orbit view
  W A S D            Move camera target
  Q / E              Move target down / up

  SIMULATION
  ---------------------------------------------------------------
  Space              Pause / Resume
  + / -              Increase / Decrease speed
  R                  Reset scene to default

  TOGGLES
  ---------------------------------------------------------------
  O                  Orbit paths
  L                  Planet & moon labels
  B                  Asteroid belt
  N                  Atmospheres
  K                  Moon orbit lines
  J                  Star field
  G                  Reference grid
  M                  Comet
  H                  HUD (Heads-Up Display)
  F1                 Help panel
  F11                Fullscreen
  Esc                Exit

========================================================================
  TECHNICAL DETAILS
========================================================================

  Libraries Used
  ---------------------------------------------------------------
  OpenGL    Renders all 2D/3D graphics (fixed-function pipeline)
  GLU       gluPerspective() and gluLookAt() for camera & projection
  FreeGLUT  Window creation, keyboard/mouse input, event loop

  Program Structure (Classroom Standard)
  ---------------------------------------------------------------
  The project follows the standard callback-based GLUT structure:

    main()
     +-- glutInit()             Initialize the toolkit
     +-- glutCreateWindow()     Create the OpenGL window
     +-- init()                 OpenGL state, lighting, stars, asteroids
     +-- glutDisplayFunc()   -> display()       Render every frame
     +-- glutReshapeFunc()   -> reshape()       Handle window resize
     +-- glutKeyboardFunc()  -> keyboardDown()  Normal key input
     +-- glutSpecialFunc()   -> specialDown()   Arrow keys & F-keys
     +-- glutMouseFunc()     -> mouseButton()   Mouse click & scroll
     +-- glutMotionFunc()    -> mouseMotion()   Mouse drag
     +-- glutTimerFunc()     -> myTimer()       16ms animation timer
     +-- glutMainLoop()         Run forever

  Graphics Concepts Demonstrated
  ---------------------------------------------------------------
  - 3D Transformations      glTranslatef() and glRotatef()
  - Perspective Projection  gluPerspective()
  - Camera Control          gluLookAt() with yaw, pitch, distance
  - Lighting                GL_LIGHT0 at Sun position
  - Material Properties     glMaterialfv() per planet
  - Depth Testing           GL_DEPTH_TEST for correct 3D occlusion
  - Double Buffering        GLUT_DOUBLE + glutSwapBuffers()
  - Alpha Blending          GL_BLEND for atmospheres, rings, trails
  - 2D Overlay              gluOrtho2D() for HUD and labels
  - Timer Animation         glutTimerFunc() at 16ms (~60 FPS)
  - Per-vertex Colouring    Custom tessellated Earth sphere with
                            continent colour map

========================================================================
  COMPATIBILITY NOTES
========================================================================

  Built with MSYS2 MinGW64 using standard <GL/glut.h> header.
  FreeGLUT-only extensions were removed for compatibility:

  Extension Removed         Replacement Used
  ------------------------  -------------------------------------------
  glutFullScreenToggle      glutFullScreen() + glutReshapeWindow()
  glutLeaveMainLoop         exit(EXIT_SUCCESS)
  glutMouseWheelFunc        Mouse buttons 3 and 4 in glutMouseFunc
  glutCloseFunc             Not needed

========================================================================
  AUTHOR
========================================================================

  Built as a computer graphics course project.
  Follows the classroom-standard GLUT callback pattern.

========================================================================
