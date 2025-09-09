//
// Created by Kevin Rodriguez on 9/8/25.
//

#include "maze.h"
#include <fstream>

// Store the maze in a 2D vector
void Maze::storeMaze(const std::string& filename) {

    std::string mazeLine;
    std::ifstream mazeFile(filename);
    grid.clear();

    // While there is a line to read continue
    while (std::getline(mazeFile, mazeLine)) {

        //hold the values of a vector row ex: {0,1,1,1,1}
        std::vector<int> row;

        //Converts the string to a vector of integers (either 0 or 1)
        for (char c : mazeLine) {
            if (c == '0') {
                row.push_back(0);
            } else if (c == '1') {
                row.push_back(1);
            }
        }

        // Once we iterate through one line push it to the 2D vector space
        grid.push_back(row);

    }

    mazeFile.close();
}




// Prints the Maze
void Maze::printMaze() {
    for (const auto &row: grid) {
        for (int cell : row) {
            std::cout << cell << " ";
        }
        std::cout << std::endl;
    }
}




//Find the endpoints of the maze
bool Maze::findEndpoints() {

    // Length and Width of the maze
    std::size_t H = grid.size();
    std::size_t W = grid[0].size();

    // To check if we have found the start
    bool haveStart = false;


    // Traverse outer edges of the maze to find 0's (entrances/exits)

    // Top row
    for (std::size_t c = 0; c < W; ++c) {
        if (grid[0][c] == 0) {
            if (!haveStart) {
                start = {0, c};
                haveStart = true;
            } else {
                end = {0, c};
                return true;
            }
        }
    }

    // Bottom row
    for (std::size_t c = 0; c < W; ++c) {
        if (grid[H - 1][c] == 0) {
            if (!haveStart) {
                start = {H - 1, c};
                haveStart = true;
            } else {
                end = {H - 1, c};
                return true;
            }
        }
    }

    // Left and right columns (skip corners to avoid double-counting)
    for (std::size_t r = 1; r + 1 < H; ++r) {
        if (grid[r][0] == 0) {
            if (!haveStart) {
                start = {r, 0};
                haveStart = true;
            } else {
                end = {r, 0};
                return true;
            }
        }

        if (grid[r][W - 1] == 0) {
            if (!haveStart) {
                start = {r, W - 1};
                haveStart = true;
            } else {
                end = {r, W - 1};
                return true;
            }
        }
    }

    // shouldn't ever reach here assuming you provide us files with exactly two endpoints
    return false;
}



// Placeholder for future implementation
bool Maze::solveMaze() {

    return false;
}
