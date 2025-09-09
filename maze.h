//
// Created by Kevin Rodriguez on 9/8/25.
//

#ifndef MAZE_H
#define MAZE_H

#include<vector>
#include<string>
#include<iostream>


struct Cell {
    size_t r; // row
    size_t c; // column
};

class Maze {
public:
    //Default constructor
    Maze() : grid(), start(), end() {
    };

    void storeMaze(const std::string& filename);
    void printMaze();

    bool findEndpoints();

    static bool solveMaze(); // Placeholder for future implementation

    // Getter functions for start and end points (for testing purposes)
    Cell getStart() const { return start; }
    Cell getEnd()   const { return end;   }; // Helper function for findEndpoints

private:
    //2D vector to store the maze
    std::vector<std::vector<int>> grid;


    //  start and end points of the maze
    Cell start;
    Cell end;



};
#endif //MAZE_H
