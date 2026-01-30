*This project has been created as part of the 42 curriculum by mmutsulk, mubersan.*

# Description

Cub3D is a 3D graphical project inspired by the classic game Wolfenstein 3D.  
Its goal is to create a simple 3D engine using raycasting, allowing the player to navigate a 2D map in a pseudo-3D perspective.  
The project focuses on graphics rendering, movement, collision detection, and handling textures and sprites using the MiniLibX library.  

# Instructions

## Compilation
To compile the project, run the following command in the root folder:
make

This will generate the executable `cub3d`.

## Execution
To run the game, use:
./cub3d path/to/map.cub

- Replace `path/to/map.cub` with the path to your map file.
- The map must follow the required format: surrounded by walls, with one player starting position and textures.

## Controls
- W – Move forward  
- S – Move backward  
- A – Move left  
- D – Move right  
- Arrow keys – Rotate the camera  
- ESC – Exit the game  

## Cleaning
To remove object files and the executable:
make fclean

# Resources

- Documentation and tutorials:
  - MiniLibX Documentation: https://harm-smits.github.io/42docs/libs/minilibx  
  - Raycasting tutorial: https://lodev.org/cgtutor/raycasting.html
  - 42 Cub3D Subject PDF

- AI Assistance:
  AI tools were used to:
  - Understand raycasting concepts and 3D projection mathematics.
  - Suggest optimizations for movement and collision detection.

All core implementation, map parsing, and rendering logic were written independently.

# Additional Notes
- The project supports textured walls and basic floor/ceiling rendering.
- Player movement is smooth with proper collision detection.
