#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "API.h"
#include <stdlib.h>

// 12-24: completed queue functions, updateSimulator, rotate commands, started getneighbor cells
// next time: add wall checking to getNeighborCells


#define MAZE_SIZE 16
#define TOTAL_CELLS 255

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
    Cell cellQueue[TOTAL_CELLS];
    int head;
    int tail;
    // Two int vars for head and tail
} Queue;

typedef struct {
    Coord mouse_pos;
    Direction mouse_dir;

    uint8_t cellWalls[MAZE_SIZE][MAZE_SIZE]; // the binary nums
    uint8_t distances[MAZE_SIZE][MAZE_SIZE]; // distances away from goal
    // 2, 2D arrays for distances of each cell, and values for cell walls

    Coord goalPos[4];
} Maze;

// Queue functions
void initQueue(Queue *q) { //initalize empty queue
    q->head = 0;
    q->tail = 0;
}

bool isQEmpty(Queue q) {
    return q.head == q.tail;
}

void queuePush(Queue *q, Cell c)
{
    if (q->tail < TOTAL_CELLS)
    {
        q->cellQueue[q->tail++] = c;
    }
}

Cell queuePop(Queue *q)
{
    return q->cellQueue[q->head++];
}


// Maze functions
void setWalls(Maze* maze, Coord pos, Direction dir)
{
    // update the target coord
    maze->cellWalls[pos.y][pos.x] |= dir_mask[dir];
    
    // update its neighbors
    switch (dir)
    {
        case NORTH:
            if (pos.y + 1 < MAZE_SIZE)
                maze->cellWalls[pos.y+1][pos.x] |= SOUTH_MASK;
            break;
        case EAST:
            if (pos.x + 1 < MAZE_SIZE)
                maze->cellWalls[pos.y][pos.x+1] |= WEST_MASK;
            break;
        case SOUTH:
            if (pos.y > 0)
                maze->cellWalls[pos.y-1][pos.x] |= NORTH_MASK;
            break;
        case WEST:
            if (pos.x > 0)
                maze->cellWalls[pos.y][pos.x-1] |= EAST_MASK;
            break;
    }

}


void scanWalls(Maze* maze) { // fill in code for changing value of the cell walls
    
    
    if (API_wallFront()) {
        setWalls(maze, maze->mouse_pos, maze->mouse_dir);
    }
    if (API_wallRight()) {
        setWalls(maze, maze->mouse_pos, ((maze->mouse_dir + 1) % 4));
    }
    if (API_wallLeft()) {
        setWalls(maze, maze->mouse_pos, ((maze->mouse_dir + 3) % 4));
    }
}

void updateSimulator(Maze maze) { // redraws the maze in simulator after each loop in main
    char distStr[8];
    for(int x = 0; x < MAZE_SIZE; x++) 
    {
        for(int y = 0; y < MAZE_SIZE; y++) 
        {
             if (maze.cellWalls[y][x] & NORTH_MASK)
                API_setWall(x,  y, 'n');
                else API_clearWall(x, y, 'n'); 
             if (maze.cellWalls[y][x] & EAST_MASK)
                API_setWall(x,  y, 'e');
                else API_clearWall(x, y, 'e');
             if (maze.cellWalls[y][x] & SOUTH_MASK)
                API_setWall(x,  y, 's');
                else API_clearWall(x, y, 's');
                if (maze.cellWalls[y][x] & WEST_MASK)
                API_setWall(x,  y, 'w');
                else API_clearWall(x, y, 'w');
                
            snprintf(distStr, sizeof(distStr), "%d", maze.distances[y][x]);
            API_setText(x, y, distStr);
        }
    }
}

// Do no not expect print statements here to work, use the print function described above
void updateMousePos(Coord* pos, Direction dir) {
    //depending on the mouse direction, increment position by one, and make sure the function is bounded so it does not increment
    //outside the maze.
    if (dir == NORTH && pos->y+1 < MAZE_SIZE)
        //printf("up");
        pos->y++;
    if (dir == SOUTH && pos->y > 0)
       // printf("down");
        pos->y--;
    if (dir == WEST && pos->x > 0)
        pos->x--;
        //printf("left");
    if (dir == EAST && pos->x + 1 < MAZE_SIZE)
        //printf("right");
        pos->x++;
}

void initMaze16x16(Maze* maze)
{
    maze->mouse_pos = (Coord) {0, 0};
    maze->mouse_dir = NORTH;

    for (int y = 0; y < MAZE_SIZE; y++) {
        for (int x = 0; x < MAZE_SIZE; x++) {
            maze->cellWalls[y][x] = 0;
            maze->distances[y][x] = TOTAL_CELLS;
        }
    }

    maze->goalPos[0] = (Coord) {7,7};
    maze->goalPos[1] = (Coord) {7,8};
    maze->goalPos[2] = (Coord) {8,7};
    maze->goalPos[3] = (Coord) {8,8};     

}

CellList* getNeighborCells(Maze* maze, Coord c) { //to be called in a while loop within Floodfill when setting each cell
    // task: if a neigbor cell is not blocked, add it to the array; cells can be given in any order in the array
    
    if (c.x < 0 || c.x >= MAZE_SIZE || c.y < 0 || c.y >= MAZE_SIZE)
        return 0;
    
    CellList* neighbor_list = malloc(sizeof(CellList));
    neighbor_list->cells = malloc(4 * sizeof(Cell)); // need to free these
    neighbor_list->size = 0;
    
    uint8_t walls = maze->cellWalls[c.y][c.x];

    // north
    if (!(walls & NORTH_MASK) && c.y + 1 < MAZE_SIZE)
    {
        neighbor_list->cells[neighbor_list->size++] = (Cell) {{c.x, c.y + 1}, NORTH};
    }

    //east
    if (!(walls & EAST_MASK) && c.x + 1 < MAZE_SIZE)
    {
        neighbor_list->cells[neighbor_list->size++] = (Cell) {{c.x +1 , c.y}, EAST};
    }

    // south
    if (!(walls & SOUTH_MASK) && c.y > 0)
    {
        neighbor_list->cells[neighbor_list->size++] = (Cell) {{c.x, c.y-1}, SOUTH};
    }
   
    // west
    if (!(walls & WEST_MASK) && c.x > 0)
    {
        neighbor_list->cells[neighbor_list->size++] = (Cell) {{c.x-1, c.y}, WEST};
    }

    return neighbor_list;
}

void turnMouse(Maze* maze, Direction target)
{
    int difference = (target - maze->mouse_dir + 4) % 4;
    switch (difference)
    {
        case 1:
            API_turnRight();
            break;
        case 2:
            API_turnRight();
            API_turnRight();
            break;
        case 3:
            API_turnLeft();
            break;
    }
    maze->mouse_dir = target;
}


void floodFill(Maze* maze, bool to_start) { // function to be called everytime you move into a new cell
    // 1. Set cell distances to max on the first call
    for (int x = 0; x < MAZE_SIZE; x++)
        for (int y = 0; y < MAZE_SIZE; y++)
            maze->distances[y][x] = TOTAL_CELLS;

    Queue mazeQueue;
    initQueue(&mazeQueue);
    
    // Setting goal cells
    if (to_start)
    {
        maze->distances[0][0] = 0;
        queuePush(&mazeQueue, (Cell) {{0, 0}, NORTH});
    }
    else
    {
        for (int i=0; i<4; i++)
        {
            Coord goalCoord = maze->goalPos[i];
            maze->distances[goalCoord.y][goalCoord.x] = 0;
            queuePush(&mazeQueue, (Cell) {goalCoord, NORTH});
        }
    }

    // BFS Loop
    while (!isQEmpty(mazeQueue))
    {
        Cell curr = queuePop(&mazeQueue);
        CellList* neighbors = getNeighborCells(maze, curr.pos);
        int currDist = maze->distances[curr.pos.y][curr.pos.x];
        // for each neighbor in neighbors, add 1 to its distance (ONLY if it's further away), and add it to the queue
        for (int i = 0; i<neighbors->size; i++)
        {
            Cell neighbor_cell = neighbors->cells[i];
            if (maze->distances[neighbor_cell.pos.y][neighbor_cell.pos.x] > currDist + 1)
            {
                maze->distances[neighbor_cell.pos.y][neighbor_cell.pos.x] = currDist + 1;
                queuePush(&mazeQueue, neighbor_cell);
            }
        }
        free(neighbors->cells);
        free(neighbors);
    }
}

// Put function calls in here to run the code, or to test various functions.
int main(){
    logText("Program started!");

    Maze maze;
    initMaze16x16(&maze);
    bool toStart = false;

    while (true)
    {
        if (maze.distances[maze.mouse_pos.y][maze.mouse_pos.x] == 0)
    {
        toStart = !toStart;
    }

    
    scanWalls(&maze);
    floodFill(&maze, toStart);
    updateSimulator(maze);


    CellList* mouse_neighbors = getNeighborCells(&maze, maze.mouse_pos);
    Direction bestDir = maze.mouse_dir;
    for (int i=0; i<mouse_neighbors->size; i++)
    {
        Coord neighborPos = mouse_neighbors->cells[i].pos;
        int curr = maze.distances[maze.mouse_pos.y][maze.mouse_pos.x]; 
        int next = maze.distances[neighborPos.y][neighborPos.x];
        if (next < curr)
        {
            bestDir = mouse_neighbors->cells[i].dir;
        }
    }
    free(mouse_neighbors->cells);
    free(mouse_neighbors);
    
    turnMouse(&maze, bestDir);
        if (API_moveForward())
        {
            updateMousePos(&maze.mouse_pos, maze.mouse_dir);
        }
    }
    return 0;
}