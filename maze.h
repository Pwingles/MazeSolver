#ifndef MAZE_H
#define MAZE_H

#include <vector>
#include <string>
#include <iostream>
#include <utility>

using Coord = std::pair<int,int>; // (row, col)

class Maze {
public:
    // Default constructor
    Maze() : grid(), start{0,0}, end{0,0} {}

    void storeMaze(const std::string& filename);
    void printMaze();
    bool findEndpoints();
    bool solveMaze();
    void printSolvedMaze();

    Coord getStart(){return start;};
    Coord getEnd() {return end;}

private:
    // 2D vector to store the maze
    std::vector<std::vector<int>> grid;

    // start and end points of the maze
    Coord start;
    Coord end;

    void tryPush(int r, int c, const Coord& from, int H, int W, std::vector<std::vector<bool>>& visited,
             std::vector<std::vector<Coord>>& parent,
             std::vector<Coord>& stack);
};

#endif // MAZE_H
