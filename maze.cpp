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


/**
 * findEndpoints()
 *
 * function that finds the Start and Endpoint of a maze
 * by traversing the edges iteratively to find a 0 and then marks the
 * coordinate in a 2D vector
 *
 * If it found the start point, search for end point and set that as well/.
 * @return
 */
bool Maze::findEndpoints() {

    // Length and Width of the maze
    int H = grid.size();
    int W = grid[0].size();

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

/**
 *Solve the maze using down right left then up search
 * in which I check all the neighbors of the current cell
 * if the neighbor is a 0 and not visited I move to that cell
 * mark it as visited and continue the search
 * if I reach a dead end I backtrack to the previous cell and try every other direction
 * if I reach the end I return true
 */
bool Maze::solveMaze() {
    // If there is nothing obviously no solution
    if (grid.empty()) {
        return false;
    }

    const int H = grid.size(); // Height
    const int W = grid[0].size(); //Width

    // visited + parent for reconstruction
    std::vector<std::vector<bool>> visited(H, std::vector<bool>(W, false)); // stores true or false for visited
    std::vector<std::vector<Coord>> parent(H, std::vector<Coord>(W, {H, W}));

    std::vector<Coord> stack; // Stack

    stack.push_back(start); // Push the start point to the top of the stack
    visited[start.first][start.second] = true; // Mark in the visit vector that this point as been visited.

    while (!stack.empty()) {


        // This is to create a current comparison
        Coord cur = stack.back(); // Copies the last item in stack
        stack.pop_back(); // Removes item in stack

        // compare our cur Coordinate
        // If we reach our TARGET or END coordinate we now want to start labeling them as -1 (for printing purposed later)
        if (cur.first == end.first && cur.second == end.second) {
            // Reconstruct path on ORIGINAL grid (mark as -1)
            size_t r = end.first, c = end.second; //Reconstructing starting from the exit coordinates
            while (!(r == start.first && c == start.second)) {
                grid[r][c] = -1; // This marks the current cell as negative 1
                Coord p = parent[r][c]; // create a new coord placeholder for parents "from" coord.
                r = p.first; c = p.second;
            }
            grid[start.first][start.second] = -1;
            return true;
        }

        /**
         *Attempt to push neighbors on to stack (if sucessful do so, and mark as visited)
         */
        // Down
        tryPush(cur.first + 1, cur.second, cur, H, W, visited, parent, stack);
        // Right
        tryPush(cur.first, cur.second + 1, cur, H, W, visited, parent, stack);
        // Up
        tryPush(cur.first - 1, cur.second, cur, H, W, visited, parent, stack);
        // Left
        tryPush(cur.first, cur.second - 1, cur, H, W, visited, parent, stack);

    }

    // No path stack is EMPTY
    return false;
}

void Maze::printSolvedMaze() {
    for (const auto &row : grid) {
        for (int cell : row) {
            if (cell == -1) {
                std::cout << "\033[34m*\033[0m" ; // Mark the path with '*'
            }
            else {
                std::cout << cell;
            }
        }
        std::cout << std::endl;
    }
}




// Helper function of the algorithm
void Maze::tryPush(int r, int c, const Coord& from, int H, int W, std::vector<std::vector<bool>>& visited,
                    std::vector<std::vector<Coord>>& parent, std::vector<Coord>& stack) {

    if (0 <= r && r < H && 0 <= c && c < W && grid[r][c] == 0 && !visited[r][c]) {
        visited[r][c] = true;
        parent[r][c] = from; // This records where we came from
        stack.push_back({r, c});
    }

}
