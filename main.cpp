#include <iostream>
#include "maze.h"



int main() {

    std::string filename;
    Maze maze;

    // Get userinput for the filename
    std::cout << "What is the name of the maze file?: ";
    std::cin >> filename;

    // Store the maze in the 2D vector
    maze.storeMaze(filename);
    std::cout << "Maze stored in 2D vector sucessfully stored into a 2d Vector" << std::endl;

    // Print the Maze
    maze.printMaze();

    // Find the endpoints
    maze.findEndpoints();

    // Print the start and end points
    Cell start = maze.getStart();
    Cell end   = maze.getEnd();
    std::cout << "Start: (" << start.r << ", " << start.c << ")\n";
    std::cout << "End:   (" << end.r   << ", " << end.c   << ")\n";


    return 0;
}