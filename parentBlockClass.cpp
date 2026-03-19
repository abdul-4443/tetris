#include"blocks.h"
#include "setup.h"

parentBlockClass::parentBlockClass(){
    gridSize = 30;
    rotationState = 0;
    rowOffset = 0;
    columnOffset = 0;
    colors = GetCellColors();
}

void parentBlockClass::draw(int offset_x, int offset_y){
    vector<position> tiles = getCellPosition();
    for(position item: tiles){
        DrawRectangle(item.column * gridSize + offset_x, item.row * gridSize + offset_y, gridSize - 1, gridSize - 1, colors[id]);
    }
}

void parentBlockClass::movement(int rows, int columns){
    rowOffset += rows;
    columnOffset += columns;
}
vector<position> parentBlockClass::getCellPosition(){
    vector<position> tiles = cells[rotationState];
    vector<position> movedTiles;
    for(position item: tiles){
        position newPosition(item.row + rowOffset, item.column + columnOffset);
        movedTiles.push_back(newPosition);
    }
    return movedTiles;
}
void parentBlockClass::rotate(){
    rotationState++;
    if(rotationState == (int)cells.size()){
        rotationState = 0;
    }
}
void parentBlockClass::antiRotate(){
    rotationState--;
    if(rotationState == -1){
        rotationState = cells.size() - 1;
    }
}