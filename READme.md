# Project 1 — Maze Solver

## Student Information
- **Name:** Kevin Rodriguez
- **Student ID:** 008858727
- **Repository Link:** https://github.com/Pwingles/MazeSolver 

## Collaboration & Sources
This project is my own work.

External resources used:
- **ChatGPT:** I used it to review my code against the spec.
Was also used to learn how to take a file from Build & Run to amke my file non-interactive
- **LearnCPP.com:** 17.13 — Multidimensional std::array (used logic on vectors)

## Implementation Details
- **Language & Tools:** C++20, g++, standard library only.
- **Data Structures:**
    - `std::vector<std::vector<int>> grid` — stores the maze (`0=open`, `1=wall`, `-1=solution path`).
    - `std::vector<std::vector<bool>> visited` — marks explored cells.
    - `std::vector<std::vector<Coord>> parent` — backpointers for path reconstruction.
    - `std::vector<Coord>` — **explicit stack** (iterative backtracking).
- **Endpoints:** Automatically detected as the only two `0`s on the border (start first found, then target).
- **Algorithm:** Iterative DFS with a stack (no recursion). Explore neighbors in order **down, right, up, left** through open cells; backtrack by popping when stuck. Once target is reached, reconstruct the path via `parent` and mark path cells as `-1`.
- **Output:** Same shape as input (no spaces between characters).
    - I mark the path with `*` (optionally colored blue via ANSI).
    - If no path exists, the program prints exactly:
      ```
      No solution is possible
      ```

## There is a DEVLOG.md to be able to breakdown the program

## How to Build & Run (Blue)
```bash
g++ -std=c++20 *.cpp
./a.out maze.txt
``` 
