# 🕹️ Console-FPS: 3D Raycaster Engine

A retro pseudo-3D First-Person Shooter engine running entirely inside the Windows Command Prompt (`cmd.exe`), built using modern C++ and the Win32 Console API.

## ✨ Engine Features
* **Delta-Time Movement:** Tracks precise frame-times (`fFrameTime`) using `<chrono>` so movement speed remains consistent across different hardware.
* **Dynamic Unicode Shading:** Maps geometric distances to dense block characters (`0x2588` to `0x2591`) to simulate deep 3D wall perspectives.
* **Procedural Floor Gradients:** Renders custom depth layers beneath the horizon line using structural typography weights (`#`, `x`, `.`, `-`).
* **Control Scheme:** Optimized layout preset built for native AZERTY formatting keys.

## 🎮 Navigation Layout
* **Z:** Move Forward
* **S:** Move Backward
* **Q:** Turn Left
* **D:** Turn Right

## 🔨 How to Build and Run
This project targets the Windows API directly. 

1. Save the code into a file named `main.cpp`.
2. Open your **Developer Command Prompt for Visual Studio**.
3. Compile using the MSVC compiler command:
   ```bash
   cl /EHsc main.cpp /Fe:ConsoleFPS.exe
