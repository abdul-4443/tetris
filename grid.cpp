#include<iostream>
#include"layoutGrid.h"
#include"colors.h"
using namespace std;

layoutGrid::layoutGrid(){
    rows = 20;
    columns = 10;
    gridSize = 30;
    offsetX = 20;
    offsetY = 10;
    initialization();
    colors = GetCellColors();
}
void layoutGrid::initialization(){
    for(int r = 0; r < rows; r++){
        for(int c = 0; c < columns; c++){
            grid[r][c] = 0;
        }
    }
}
void layoutGrid::print(){
    for(int r = 0; r < rows; r++){
        for(int c = 0; c < columns; c++){
            cout << grid[r][c] << " ";
        }
        cout << endl;
    }
}
void layoutGrid::draw(){
    for(int r = 0; r < rows; r++){
        for(int c = 0; c < columns; c++){
            int gridValue = grid[r][c];
            DrawRectangle(c * gridSize + offsetX, r * gridSize + offsetY, gridSize - 1, gridSize - 1, colors[gridValue]);
        }
    }
}
bool layoutGrid::isOutsideGrid(int row, int column){
    if(row >= 0 && row < rows && column >= 0 && column < columns){
        return false;
    }
    return true;
}

bool layoutGrid::isCellEmpty(int row, int column){
    if(grid[row][column] == 0){
        return true;
    }
    return false;
}
int layoutGrid::clearFullRows(){
    int completedRows = 0;
    for(int row = rows - 1; row >= 0; row--){
        if(isRowComplete(row)){
            clearRow(row);
            completedRows++;
        }
        else if(completedRows > 0){
            moveRowDown(row, completedRows);
        }
    }
    return completedRows;
}
bool layoutGrid::isRowComplete(int row)
{
    for(int column = 0; column < columns; column ++){
        if(grid[row][column] == 0){
            return false;
        }
    }
    return true;
}
void layoutGrid::clearRow(int row){
    for(int column = 0; column < columns; column++){
        grid[row][column] = 0;
    }
}
void layoutGrid::moveRowDown(int row, int rows){
    for(int column = 0; column < columns; column++){
        grid[row + rows][column] = grid[row][column];
        grid[row][column] = 0;
    }
}
