#pragma once
#include<vector>
#include<map>
#include"position.h"
#include"colors.h"
using namespace std;

class parentBlockClass{
private:
    int gridSize;
    int rotationState;
    int rowOffset;
    int columnOffset;
    vector<Color> colors;
public:
    parentBlockClass();
    int id;
    map<int, vector<position>> cells;
    void draw(int offset_x, int offset_y);
    void movement(int rows, int columns);
    vector<position> getCellPosition();
    void rotate();
    void antiRotate();
};