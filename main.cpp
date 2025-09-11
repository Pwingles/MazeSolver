#include <iostream>
#include "maze.h"


/**
 * Non-interactive main
 */
int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <maze-file>\n";
        return 1;
    }

    // Create the maze
    Maze maze;
    try {
        maze.storeMaze(argv[1]); // Store the maze in a 2D vector of chars
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }


    // if no endpoints then no maze is possible
    if (!maze.findEndpoints()) {
        std::cout << "No solution is possible\n";
        return 0;
    }

    // If maze is solvable then print out
    if (maze.solveMaze()) {
        maze.printSolvedMaze();
    } else {
        std::cout << "No solution is possible\n";
    }
    return 0;
}


/**
 *
 *
 * OLD MAIN (Interactive)
* int main() {

    std::string filename;
    Maze maze;

    // Get userinput for the filename
    std::cout << "What is the name of the maze file?: ";
    std::cin >> filename;

    // Store the maze in the 2D vector
    maze.storeMaze(filename);


    // Find the endpoints
    maze.findEndpoints();

   // Print the start and end points
    Coord start = maze.getStart();
    Coord end   = maze.getEnd();
    std::cout << "Start: (" << start.first << ", " << start.second << ")\n";
    std::cout << "End:   (" << end.first   << ", " << end.second   << ")\n";


    if (maze.solveMaze()) {
        maze.printSolvedMaze();
    } else {
        std::cout << "No solution is possible\n";
    }


    return 0;
}
 *
 *
 *
 */
