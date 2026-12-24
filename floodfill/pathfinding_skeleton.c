#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "API.h"
#include <stdlib.h>


#define MAZE_SIZE 16

void logText(char* text) {
    fprintf(stderr, "%s\n", text);
    fflush(stderr);
}


// direction
char dir_chars[4] = {'n', 'e', 's', 'w'};

// allows you to use bitwise OR when updating which walls are present in a cell
// also allows you to bitwise AND
int dir_mask[4] = {0b1000, 0b0100, 0b0010, 0b0001};

typedef enum {
    NORTH = 0,
    EAST = 1,
    SOUTH = 2,
    WEST = 3
} Direction;

typedef enum {
    NORTH_MASK = 0b1000,
    EAST_MASK  = 0b0100,
    SOUTH_MASK = 0b0010,
    WEST_MASK  = 0b0001
} DirectionBitmask;

typedef struct {
    int x;
    int y;
} Coord;

typedef struct {
    Coord pos;
    Direction dir;
} Cell;

typedef struct {
    int size;
    Cell* cells;
} CellList;

// TODO: Based on how we described the queue in lecture, figure out what data it should store (or ask an llm)
typedef struct {
    // Cell object array with max size
    int head;
    int tail;
    // Two int vars for head and tail
} Queue;

typedef struct {
    Coord mouse_pos;
    Direction mouse_dir;

    uint8_t cellWalls[MAZE_SIZE][MAZE_SIZE];

    // 2, 2D arrays for distances of each cell, and values for cell walls

    Coord* goalPos;
} Maze;

// Queue functions
void initQueue(Queue *q) { //initalize empty queue
    
}

bool isQEmpty(Queue q) {
    
}



// Maze functions
void scanWalls(Maze* maze) { // fill in code for changing value of the cell walls
    if (API_wallFront()) {
        
    }
    if (API_wallRight()) {
        
    }
    if (API_wallLeft()) {
        
    }
}

void updateSimulator(Maze maze) { // redraws the maze in simulator after each loop in main
    for(int x = 0; x < MAZE_SIZE; x++) 
    {
        for(int y = 0; y < MAZE_SIZE; y++) 
        {
            // Commented out for testing purposes, uncomment when testing the function or else you cannot run main with each statement empty
            // if (maze.cellWalls[y][x] & NORTH_MASK)
            //     // API set walls for some direction
            // if (maze.cellWalls[y][x] & EAST_MASK)
            //     // API set walls for some direction
            // if (maze.cellWalls[y][x] & SOUTH_MASK)
            //     // API set walls for some direction
            // if (maze.cellWalls[y][x] & WEST_MASK)
            //     // API set walls for some direction
        }
    }
}

// Do no not expect print statements here to work, use the print function described above
void updateMousePos(Coord* pos, Direction dir) {
    //depending on the mouse direction, increment position by one, and make sure the function is bounded so it does not increment
    //outside the maze.
    if (dir == NORTH)
        printf("up");
        // increment in some direction
    if (dir == SOUTH)
        printf("down");
        // increment in some direction
    if (dir == WEST)
        // increment in some direction
        printf("left");
    if (dir == EAST)
        printf("right");
        // increment in some direction
}

CellList* getNeighborCells(Maze* maze, Coord c) { //to be called in a while loop within Floodfill when setting each cell
    return NULL;  
};

void floodFill(Maze* maze, bool to_start) { // function to be called everytime you move into a new cell
    
}

// Put function calls in here to run the code, or to test various functions.
int main(){
    logText("Program started!");
    API_moveForward();
    API_moveForward();


    return 0;
}