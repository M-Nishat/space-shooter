# Space Shooter

A 2D arcade space shooter built with **C++**, **OpenGL** and **FreeGLUT**. Pilot a fighter through a scrolling starfield, shoot waves of enemy ships, and defeat a boss to win the game. All graphics are drawn from basic OpenGL primitives in an 800x600 window, animated by a 16 ms (~60 FPS) timer.

## Screenshots

### Gameplay — dodging enemies and firing
![Gameplay](screenshots/gameplay.png)

### Boss encounter — boss HP bar at 1000 points
![Boss fight](screenshots/boss-fight.png)

### Game over — final score and restart prompt
![Game over](screenshots/game-over.png)

## Features
- Player spacecraft movement in all four directions with boundary clamping
- Rapid projectile firing with cooldown, plus enemy and boss bullets
- Scrolling three-layer starfield and drifting, randomly scaled enemy waves
- Circular hit-radius collision detection and hit-flash feedback
- Score, lives, boss warning and boss HP bar HUD
- Boss fight at 1000 points with a three-way spread attack and enraged phase below half HP
- Game Over / You Win banners with final score and restart flow

## Controls

| Key | Action |
| --- | --- |
| `W` / `S` | Move up / down |
| `A` / `D` | Move left / right |
| `Space` (hold) | Fire repeatedly (once every 10 frames) |
| `R` | Restart after winning or losing |

## Gameplay & Scoring
- The player starts with **10 lives** and a score of **0**. Each enemy bullet or ship collision costs one life.
- Six enemies are active at a time; destroyed, crashed or escaped enemies respawn above the screen.
- Destroying an enemy ship awards **+10 points**; escaping enemies award nothing.
- At **1000 points**, a flashing `WARNING: BOSS!` appears for about 2 seconds before the boss enters.
- The boss has **250 HP** and fires three bullets at a time (more frequently below half HP). Each hit awards **+15 points** and removes **10 HP**, so 25 hits defeat it.
- Defeating the boss grants a **+500 bonus** and shows `YOU WIN!`; losing all lives shows `GAME OVER`. Press `R` to play again.

## Tech Stack
- **Language:** C++
- **Graphics & Windowing:** OpenGL, FreeGLUT (with GLU)
- **Platform:** Windows (`windows.h` is used)

## Getting Started

### Prerequisites
- A C++ compiler (`g++`, e.g. MinGW-w64 on Windows)
- FreeGLUT development libraries

### Build & Run
```bash
g++ main.cpp -o space_shooter.exe -lfreeglut -lopengl32 -lglu32
./space_shooter.exe
```
