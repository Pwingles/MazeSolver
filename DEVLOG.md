# Alpha (Pre complete program)
## v0.1
- Implement file reading entire string at a time
## v0.2 Function implementation
- Convert char to int
- Store integers into 2D vector called maze
- Update the printing of the maze to print the 2D vector instead of strings.
### Function implement to store the maze into a 2D Vector
```
// Stores file content into a 2D vector
void storeMaze(std::vector<std::vector<int>>& maze, const std::string& filename) {  
	
    std::string mazeLine;  
    std::ifstream mazeFile(filename);  
	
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
        maze.push_back(row);  
  
    }  
  
    mazeFile.close();  
}
```
### Function implement to print maze
```
// Prints the Maze  
void printMaze(const std::vector<std::vector<int>> &maze) {  
    for (const auto &row: maze) {  
        for (int cell : row) {  
            std::cout << cell << " ";  
        }  
        std::cout << std::endl;  
    }  
}
```

## v0.2.1 Class implementation
- Main was getting to clunky so I decided it was the perfect time to move all the maze functions into its own class.


**The class for maze as of now has two functions**
- storing the maze into a 2D vector
- printing out that 2D vector.
### maze.h

```
//  
// Created by Kevin Rodriguez on 9/8/25.  
//  
  
#ifndef MAZE_H  
#define MAZE_H  
  
#include<vector>  
#include<string>  
#include<iostream>  
  
class Maze {  
public:  

	//Default constructor
	Maze() : grid{};
    void storeMaze(const std::string& filename);  
    void printMaze();  
private:  
    //2D vector to store the maze  
    std::vector<std::vector<int>> grid;  
};  
#endif //MAZE_H
```
### maze.cpp
```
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
```
### main.cpp
```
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
  
    return 0;  
}
```
## v0.3.0 Initial Attempt at finding start and end
```
//Find the enpoints of the maze  
bool Maze::findEndpoints() {  
  
    //Have we found start?  
    bool foundStart = false;  
  
    while (!foundStart) {  
        start = {0, findPoint()};  
        foundStart = true;  
    }  
        end = {findPoint(), 0};  
  
    std::cout << "Start Point: (" << start.r << ", " << start.c << ")" << std::endl;  
    std::cout << "End Point: (" << end.r << ", " << end.c << ")" << std::endl;  
    return false;  
}  
  
  
  
int Maze::findPoint() const {  
    // High and Width of grid  
    std::size_t height = grid.size();  
    std::size_t width = grid[0].size();  
  
  
    // Check the first and last rows for endpoints  
    for (int x = 0; x < width; ++x) {  
  
        if (grid[0][x] == 0) { // Top row check if there is a 0 in there and set it as the start or finish if not occupied  
            return x;  
        }  
  
        if (grid[x][0] == 0) { // Bottom row checking for start or endpoint  
            return x;  
        }  
    }  
  
    //Check left and right side  
    for (int y = 0; y < height; ++y) {  
        if (grid[y][0] == 0) {  
            return y;  
        }  
        if (grid[y][width - 1] == 0) {  
            return y;  
        }  
    }  
    return -1;  
}
```
- There was a few issues, it would find the same start and endpoint
- Also would not print out the right row, column format.
- I did

## v0.3.1
**What's changed?**
- I have since adjusted the cell Struct to use size_t and will be using it going forward.
- Removed helper function as it caused me scope confusion
- simpler naming convention H and W for height and width
- individual for loops per each top, bottom, side checks for start and end.
- All iterations follow the same skeleton
``` 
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
            } 
            else {  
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
            }
            else {  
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
            } 
            else {  
                end = {r, 0};  
                return true;  
            }  
        }  
  
        if (grid[r][W - 1] == 0) {  
            if (!haveStart) {  
                start = {r, W - 1};  
                haveStart = true;  
            } 
            else {  
                end = {r, W - 1};  
                return true;  
            }  
        }  
    }  
  
    // shouldn't ever reach here assuming you provide us files with exactly two endpoints  
    return false;  
}
```
## v0.4.0 Introduction to solveMaze()
- got rid of Struct Cell and went with pair<int,int> for better understandability (everything is functionally the same)
- Started with base case.
- Created two more 2D vectors to mimimc coordinates of the maze visited, and parent.
- Visited marks whether or not a particular coordinate has been visited already
- Parent keeps track of the cell that is before it (useful for reconstructing from the stack)
### Initiate the stack
```
std::vector<Coord> stack; // Stack  
stack.push_back(start); // Push the start point to the top of the stack  
visited[start.first][start.second] = true; // Mark as visited 
```
### Base case no maze to solve
```
// If there is nothing obviously no solution  
if (grid.empty()) {  
    return false;  
}

```

## v0.4.1 Algorithm
- Approach with order: Down, Right, Up, Left (similar to lab)
- Create a helper function that attempts to push the neighboring coord. Given it's not traversed and or open.

### tryPush helper Function
```
void Maze::tryPush(int r, int c, const Coord& from, int H, int W, std::vector<std::vector<bool>>& visited,std::vector<std::vector<Coord>>& parent, std::vector<Coord>& stack) {
  
  
if (0 <= r && r < H && 0 <= c && c < W && grid[r][c] == 0 && !visited[r][c]) {  
    visited[r][c] = true;  
    parent[r][c] = from; // This records where we came from  
    stack.push_back({r, c});  
}

```

### Call in while loop
This, given a current coordinate  try going D,R,U, L to find an open cell to populate

```
// While stack isn't empty
while(!stack.empty()) {
	
	// Attempt to find the next open cell. 
	
	// Down
	tryPush(cur.first + 1, cur.second, cur, H, W, visited, parent, stack);  
	// Right  
	tryPush(cur.first, cur.second + 1, cur, H, W, visited, parent, stack);  
	// Up  
	tryPush(cur.first - 1, cur.second, cur, H, W, visited, parent, stack);  
	// Left  
	tryPush(cur.first, cur.second - 1, cur, H, W, visited, parent, stack);
	
}
```

### Case 2 (when to stop)
- We stop when we either reach the end coordinates
- We stop if stack becomes empty after deleting itself
### Check if we reached the end point
```
// Current point of traversal
Coord cur = stack.back();

if (cur.first == end.first && cur.second == end.second)
```

### Check if the stack become empty (no more blocks to traverse)
```
while(!stack.empty()) {
	stack.pop_back(); // When this happens when there is no elements left
}

return false;
```

## v0.5 Backtracking

- We back track with a while loop
- Coord p = parent [ r ]  [ c ]  is the main player here that brings up the previous stored coordinates that are stored in parent.
```
if (cur.first == end.first && cur.second == end.second) {  
    // Reconstruct path on ORIGINAL grid (mark as -1)  
    size_t r = end.first, c = end.second; //Reconstructing starting from the back
    while (!(r == start.first && c == start.second)) {  
        grid[r][c] = -1; // This marks the current cell as negative 1  
        Coord p = parent[r][c]; // (this holds the value of previous coord)
        r = p.first; c = p.second;  
    }  
    grid[start.first][start.second] = -1;  
    return true;  
}
```
## v.0.6.0 Print output
**Print out 2D vector that should have the path marked as -1** (Convert -1 to blue asterisk)
```
void Maze::printSolvedMaze() {  
    for (const auto &row : grid) {  
        for (int cell : row) {  
            if (cell == -1) {  
                std::cout << "\033[34m*\033[0m" ; // Mark the path with '*'  
            }  
            else {  
                std::cout << cell;  
            }  
            std::cout << " ";  
        }  
        std::cout << std::endl;  
    }  
}
```


## v1.0 Project specifications
**What needs adjusting**
- Removed the spaces that printed in between each cell.
- Update main to be non-interactive
