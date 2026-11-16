# Sokoban Solver (C++)

An automated solver for the puzzle game **Sokoban**, built in modern **C++** (C++17) using the A star pathfinding algorithm.

---

## Features

* **Optimal Pathfinding:** Uses the A\* algorithm to find the shortest sequence of moves required to solve a given level.
* **Data Structures:**
  * **Min-Heap** (`std::priority_queue`) for the Open List to extract the node with the lowest $f(n)$ cost in $O(\log N)$ time.
  * **Red-Black Trees** (`std::set` and `std::map`) for the Closed List and parent tracking (`cameFrom`), ensuring $O(\log N)$ lookup and insertion.
* **Admissible Heuristic:** Computes the sum of minimum Manhattan distances between each box and its closest depot, with depot coordinates cached at initialization to avoid redundant grid scans.
* **Path Reconstruction:** Traces back the parent states from the goal node to the initial state to output the exact sequence of moves (Up, Down, Left, Right).
* **Canonical State Representation:** Sorts box coordinates within each `AStarState` to guarantee unique keys in STL containers and prevent duplicate state exploration.

---

## Architecture

* `AStarSolver`: Core solver engine handling the A\* search loop, neighbor generation, move simulation, and path reconstruction.
* `AStarNode`: Search tree node storing the current game state alongside $g(n)$, $h(n)$, and $f(n)$ costs.
* `AStarState`: Immutable snapshot of the game state (player coordinates and sorted box coordinates).
* `Map`: Grid representation managing walls, depots, and initial entity positions.

---

## Prerequisites & Build

* A **C++17** compliant compiler (GCC, Clang, or MSVC).
* **Qt / QMake** (or CMake depending on your build setup).

## Future Improvements

* Game & Visual Enhancements: Improve the graphical interface and overall user experience (level selection, step-by-step solution playback, and visual polish).
* AI-Driven Heuristic: Experiment with replacing or augmenting the Manhattan distance heuristic with a learned heuristic powered by a machine learning model (e.g., a neural network trained to estimate remaining push costs and detect deadlocks).