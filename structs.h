#ifndef STRUCTS_H
#define STRUCTS_H

#include "consts.h"

typedef struct
{
    bool isAlive;
} Cell;

typedef struct GameModel
{
    Cell grid[GRID_WIDTH][GRID_HEIGHT];
} GameModel;

typedef struct Coordinate
{
    int row;
    int column;
} Coordinate;

#endif
